///
/// @file IPwmOutput.hpp
/// @brief Interface for a pin that outputs a pulse-width modulated signal.
///

#pragma once

#include <sparq/Common/NonCopyable.hpp>

#include <chrono>

namespace sparq::hal
{
    /// @brief A pin that repeats a pulse (pulse-width modulation), for example to control a motor or to dim an LED.
    class IPwmOutput : NonCopyable
    {
    public:

        /// @brief Sets how long the pin is active in each period.
        /// @param newPulseWidth The active time in each period. Anything above the period means always active.
        virtual void setPulseWidth(std::chrono::nanoseconds newPulseWidth) noexcept = 0;

        /// @brief Reads the period of the pulse train.
        /// @return The time from the start of one pulse to the start of the next.
        [[nodiscard]] virtual std::chrono::nanoseconds getPeriod() const noexcept = 0;

        /// @brief Sets the pulse width as a percentage of the period.
        /// @param newDutyCyclePercent 0 is always off and 100 is always on. Values outside are limited.
        void setDutyCyclePercent(float newDutyCyclePercent) noexcept;

    protected:

        /// @brief Only the platform implementation can destroy the output.
        ~IPwmOutput() = default;
    };
}
