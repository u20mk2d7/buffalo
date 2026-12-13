#include "tick_math.hpp"

#include <cmath>
#include <cstdint>
#include <optional>

#ifdef __SIZEOF_INT128__

std::optional<buffalo::algebra::PriceTicks>
buffalo::algebra::priceToTick(double price, double tickSize)
{
  if (!std::isfinite(price) || !std::isfinite(tickSize) || tickSize <= 0.0)
  {
    return std::nullopt;
  }

  // Largest integer power of two safely below INT64_MAX and exact in IEEE 754
  // double.
  constexpr double kMax = static_cast<double>(1ULL << 62);
  constexpr double kMin = -kMax;

  double scaled = std::nearbyint(price / tickSize);

  if (scaled < kMin || scaled > kMax) { return std::nullopt; }

  return PriceTicks{static_cast<std::int64_t>(scaled)};
}

double buffalo::algebra::tickToPrice(buffalo::algebra::PriceTicks priceTicks,
                                     double tickSize)
{ return priceTicks.ticks * tickSize; }

double buffalo::algebra::notionalCurrency(PriceTicks p, QtyLots q,
                                          double tickSize, double lotSize)
{
<<<<<<< HEAD
  const __int128 prod = static_cast<__int128>(p.ticks * q.lots);
  double unitVal = tickSize * lotSize;

  return;
}

=======
  return static_cast<double>(priceTicks.ticks) * tickSize;
}

double notionalCurrency(buffalo::algebra::PriceTicks p,
                        buffalo::algebra::QtyLots q, double tickSize,
                        double lotSize)
{
  const __int128 testInt128 =
      static_cast<__int128>(p.ticks) * static_cast<__int128>(q.lots);

  const double price = buffalo::algebra::tickToPrice(p, tickSize);
  const double amount =
      static_cast<double>(q.lots) * static_cast<double>(lotSize);

  return price * amount;
}

>>>>>>> 5c9ed65 (update)
#endif // __SIZEOF_INT128__
