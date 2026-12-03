
#include "buffalo/core/formulas.hpp"

#include <benchmark/benchmark.h>
#include <cstddef>
#include <vector>

static void BM_CompoundReturn(benchmark::State &state)
{
  const double rate = 0.001;
  const auto periods = static_cast<std::size_t>(state.range(0));

  for (auto _ : state)
  {
    const double result = buffalo::core::compound_return(rate, periods);
    benchmark::DoNotOptimize(result);
  }
}
BENCHMARK(BM_CompoundReturn)->Arg(10)->Arg(100)->Arg(1000);

static void BM_SimpleMovingAverage(benchmark::State &state)
{
  const auto n = static_cast<std::size_t>(state.range(0));
  std::vector<double> series(n, 100.0);
  for (std::size_t i = 0; i < n; ++i)
  {
    series[i] += static_cast<double>(i % 50) * 0.25;
  }

  for (auto _ : state)
  {
    const double avg = buffalo::core::simple_moving_average(series);
    benchmark::DoNotOptimize(avg);
    benchmark::ClobberMemory();
  }
}
BENCHMARK(BM_SimpleMovingAverage)->RangeMultiplier(8)->Range(64, 32768);