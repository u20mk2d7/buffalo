/**
 * Module 1 — The Structure of Numbers -> tick_math.hpp:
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
#include <iostream>
#include <optional>

namespace buffalo::algebra
{

struct PriceTicks
{
  std::int64_t ticks{0};
  bool operator==(const PriceTicks &) const = default;
};

inline std::ostream &operator<<(std::ostream &os, const PriceTicks &pt)
{
  return os << "PriceTicks{" << pt.ticks << "}";
}

struct QtyLots
{
  std::int64_t lots{0};
};

/// Converts a currency price into integer ticks using the active rounding mode
/// (default: round-to-nearest-even via std::nearbyint).
std::optional<PriceTicks> priceToTick(double price, double tickSize);

double tickToPrice(PriceTicks p, double tickSize);

} // namespace buffalo::algebra
