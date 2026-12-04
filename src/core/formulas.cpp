#include "core/formulas.hpp"

#include <cmath>
#include <numeric>
#include <span>
#include <array>
#include <iostream>
#include <span>

namespace buffalo::core
{

double compound_return(double rate_per_period, std::size_t periods)
{
  if (periods == 0) { return 0.0; }
  const double base = 1.0 + rate_per_period;
  return std::pow(base, static_cast<double>(periods)) - 1.0;
}

double simple_moving_average(std::span<const double> values)
{
  if (values.empty()) { return 0.0; }
  const double sum = std::accumulate(values.begin(), values.end(), 0.0);
  return sum / static_cast<double>(values.size());
}

} // namespace buffalo::core