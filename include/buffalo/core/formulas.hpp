#pragma once

#include <cstddef>
#include <span>

namespace buffalo::core
{

// Simple compound return formula: (1 + r)^periods - 1
double compound_return(double rate_per_period, std::size_t periods);

// Simple moving average over a non-empty span; returns 0.0 if empty
double simple_moving_average(std::span<const double> values);

} // namespace buffalo::core