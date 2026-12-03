#include "buffalo/core/formulas.hpp"

#include <array>
#include <gtest/gtest.h>

TEST(BuffaloFormulasTest, CompoundReturnHandlesZeroPeriodsAndPositiveRate)
{
  EXPECT_NEAR(buffalo::core::compound_return(0.05, 0), 0.0, 1e-12);
  // (1 + 0.10)^2 - 1 = 0.21
  EXPECT_NEAR(buffalo::core::compound_return(0.10, 2), 0.21, 1e-12);
}

TEST(BuffaloFormulasTest, SimpleMovingAverageHandlesEmptyAndNonEmptySpan)
{
  const std::array<double, 0> empty{};
  EXPECT_DOUBLE_EQ(buffalo::core::simple_moving_average(empty), 0.0);

  const std::array<double, 4> series{10.0, 20.0, 30.0, 40.0};
  EXPECT_NEAR(buffalo::core::simple_moving_average(series), 25.0, 1e-12);
}