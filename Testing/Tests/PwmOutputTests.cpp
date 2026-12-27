///
/// @file PwmOutputTests.cpp
/// @brief Unit tests for pulse-width modulation duty cycle handling.
///

#include <sparq/HardwareAbstractionLayer/IPwmOutput.hpp>

#include <gtest/gtest.h>

using namespace sparq;
using namespace std::chrono_literals;

namespace
{
    /// @brief Fake PWM output with a fixed 20 ms period for tests.
    class FakePwmOutput final : public hal::IPwmOutput
    {
    public:

        /// @brief Records the requested pulse width.
        /// @param newPulseWidth The pulse width to remember.
        void setPulseWidth(std::chrono::nanoseconds newPulseWidth) noexcept override
        {
            this->pulseWidth = newPulseWidth;
        }

        /// @brief Returns the fixed test period.
        /// @return 20 milliseconds.
        [[nodiscard]] std::chrono::nanoseconds getPeriod() const noexcept override
        {
            return 20ms;
        }

        /// @brief Last requested pulse width.
        std::chrono::nanoseconds pulseWidth{ 0 };
    };
}

/// @brief A 25 percent duty cycle is 5 ms of a 20 ms period.
TEST(PwmOutputTests, DutyCycleIsAShareOfThePeriod)
{
    FakePwmOutput output;
    output.setDutyCyclePercent(25.0F);
    EXPECT_EQ(output.pulseWidth, 5ms);
}

/// @brief A duty cycle above 100 percent is limited to the whole period.
TEST(PwmOutputTests, DutyCycleIsLimitedToOneHundredPercent)
{
    FakePwmOutput output;
    output.setDutyCyclePercent(250.0F);
    EXPECT_EQ(output.pulseWidth, 20ms);
}
