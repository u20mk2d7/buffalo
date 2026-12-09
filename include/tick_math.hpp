/**
 * Module 1 — The Structure of Numbers $\rightarrow$ tick_math.hpp (Start Here):
 * Real vs. integer representation, rounding modes, and overflow-safe
 * multiplication (int64_t + __int128) for prices in ticks and quantities in
 * lots.
 *
 * 1. Learning objectives:
 * Integer numbers versus real numbers.
 * Floating-point representation and precision limitations.
 * Why financial systems often represent prices as integer ticks.
 * How rounding modes affect price and quantity conversions.
 * How to prevent integer overflow using int64_t and __int128.
 * How to convert prices into ticks and quantities into lots safely.
 */
#pragma once

#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>

namespace buffalo::algebra
{

struct PriceTicks
{
  std::int64_t ticks{0};

  [[nodiscard]] friend constexpr PriceTicks operator+(PriceTicks a,
                                                      PriceTicks b) noexcept
  {
    return PriceTicks{a.ticks + b.ticks};
  }

  [[nodiscard]] friend constexpr PriceTicks operator-(PriceTicks a,
                                                      PriceTicks b) noexcept
  {
    return PriceTicks{a.ticks - b.ticks};
  }

  [[nodiscard]] friend constexpr bool operator==(const PriceTicks &a,
                                                 const PriceTicks &b) noexcept
  {
    return a.ticks == b.ticks;
  };
};

// Represents a quantity using integer lots.
struct QtyLots
{
  std::int64_t lots{0};

  [[nodiscard]] friend constexpr QtyLots operator+(QtyLots a,
                                                   QtyLots b) noexcept
  {
    return QtyLots{a.lots + b.lots};
  }

  [[nodiscard]] friend constexpr QtyLots operator-(QtyLots a,
                                                   QtyLots b) noexcept
  {
    return QtyLots{a.lots - b.lots};
  }

  [[nodiscard]] friend constexpr bool operator==(const QtyLots &a,
                                                 const QtyLots &b) noexcept
  {
    return a.lots == b.lots;
  };
};

// Converts a currency price into integer ticks using the active rounding mode
// (default: round-to-nearest-even via std::nearbyint).
[[nodiscard]] inline std::optional<PriceTicks> priceToTick(double price,
                                                           double tickSize)
{

  if (!std::isfinite(price) || !std::isfinite(tickSize) || tickSize <= 0.0)
  {
    return std::nullopt;
  }

  const double scaled = std::nearbyint(price / tickSize);
  constexpr double kMin64 =
      static_cast<double>(std::numeric_limits<std::int64_t>::min());
  constexpr double kMax64 =
      static_cast<double>(std::numeric_limits<std::int64_t>::max());

  if (scaled < kMin64 || scaled > kMax64) { return std::nullopt; }

  return PriceTicks{static_cast<std::int64_t>(scaled)};
}

[[nodiscard]] constexpr double tickToPrice(PriceTicks p,
                                           double tickSize) noexcept
{
  return static_cast<double>(p.ticks) * tickSize;
}

#if defined(__SIZEOF_INT128__)
// Raw tick-lot product in __int128 to prevent int64_t overflow.
[[nodiscard]] constexpr __int128 rawTickLotProduct(PriceTicks p,
                                                   QtyLots q) noexcept
{
  return static_cast<__int128>(p.ticks) * static_cast<__int128>(q.lots);
}

// Converts __int128 to int64_t if within range; otherwise returns std::nullopt.
[[nodiscard]] constexpr std::optional<std::int64_t>
to_i64_checked(__int128 value) noexcept
{
  constexpr __int128 kMin = std::numeric_limits<std::int64_t>::min();
  constexpr __int128 kMax = std::numeric_limits<std::int64_t>::max();
  if (value < kMin || value > kMax) { return std::nullopt; }
  return static_cast<std::int64_t>(value);
}

// Currency notional = (p.ticks * q.lots) * (tickSize * lot_size).
// Defaults to lot_size = 1.0 when `lots` already represents execution units.
[[nodiscard]] inline double notionalCurrency(PriceTicks p, QtyLots q,
                                             double tickSize,
                                             double lot_size = 1.0) noexcept
{
  const __int128 prod = rawTickLotProduct(p, q);
  const double unit_value = tickSize * lot_size;
  return static_cast<double>(prod) * unit_value;
}

// Signed price move in ticks * signed position in lots -> unscaled P&L units.
// Multiply by (tickSize * lot_size) to get currency P&L.
[[nodiscard]] constexpr __int128 rawPnLUnits(PriceTicks entry_price,
                                             PriceTicks exit_price,
                                             QtyLots signed_position) noexcept
{
  const __int128 price_diff_ticks = static_cast<__int128>(exit_price.ticks) -
                                    static_cast<__int128>(entry_price.ticks);
  return price_diff_ticks * static_cast<__int128>(signed_position.lots);
}
#endif
} // namespace buffalo::algebra