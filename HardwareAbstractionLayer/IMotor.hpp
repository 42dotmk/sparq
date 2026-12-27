///
/// @file IMotor.hpp
/// @brief Interface for a motor that spins in one direction.
///

#pragma once

#include <sparq/Common/NonCopyable.hpp>

namespace sparq::hal
{
    /// @brief A motor that spins in one direction, for example for a propeller.
    class IMotor : NonCopyable
    {
    public:

        /// @brief Sets how hard the motor spins.
        /// @param newThrottlePercent 0 stops the motor and 100 is full speed. Values outside are limited.
        virtual void setThrottlePercent(float newThrottlePercent) noexcept = 0;

        /// @brief Stops the motor by setting the throttle to 0 percent.
        void stop() noexcept;

    protected:

        /// @brief Only the platform implementation can destroy the motor.
        ~IMotor() = default;
    };
}
