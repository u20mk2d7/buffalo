#include "tick_math.hpp"
#include <cmath>
#include <gtest/gtest.h>
#include <optional>

using buffalo::algebra::PriceTicks;
using buffalo::algebra::priceToTick;

TEST(PriceToTickTest, ConvertsExactTickMultiples)
{
  auto t1 = buffalo::algebra::priceToTick(100.50, 0.25);
  ASSERT_TRUE(t1.has_value());
  EXPECT_EQ(t1->ticks, 402);
}
