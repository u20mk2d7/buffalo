#include "tick_math.hpp"

#include <cmath>
#include <optional>

#include <gtest/gtest.h>

using math::algebra::PriceTicks;
using math::algebra::priceToTick;

TEST(PriceToTickTest, ConvertsExactTickMultiples)
{
  auto t1 = math::algebra::priceToTick(100.50, 0.25);
  ASSERT_TRUE(t1.has_value());
  EXPECT_EQ(t1->ticks, 402);
}
