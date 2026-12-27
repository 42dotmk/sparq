///
/// @file ResultTests.cpp
/// @brief Unit tests for Result values and error propagation.
///

#include <sparq/Common/Result.hpp>

#include <gtest/gtest.h>

using namespace sparq;

namespace
{
    /// @brief Returns 42 or a Timeout error for testing.
    Result<int> readSensor(bool shouldFail)
    {
        if (shouldFail)
        {
            return std::unexpected{ ErrorCode::Timeout };
        }
        return 42;
    }

    /// @brief Reads a sensor twice and propagates the first error.
    Result<void> readSensorTwice(bool shouldFail)
    {
        auto const firstReading = readSensor(false);
        if (!firstReading)
        {
            return std::unexpected{ firstReading.error() };
        }

        auto const secondReading = readSensor(shouldFail);
        if (!secondReading)
        {
            return std::unexpected{ secondReading.error() };
        }

        return {};
    }
}

/// @brief A successful Result stores its value.
TEST(ResultTests, SuccessHoldsTheValue)
{
    auto const result = readSensor(false);
    ASSERT_TRUE(result);
    EXPECT_EQ(*result, 42);
}

/// @brief An error from a later step reaches the original caller.
TEST(ResultTests, AFailedStepPassesItsErrorToTheCaller)
{
    auto const result = readSensorTwice(true);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error(), ErrorCode::Timeout);
    EXPECT_STREQ(describe(result.error()), "timeout");
}
