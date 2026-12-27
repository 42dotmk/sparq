///
/// @file IAnalogInputPin.hpp
/// @brief Interface for an analog input pin that measures voltage.
///

#pragma once

#include <sparq/Common/NonCopyable.hpp>
#include <sparq/Common/Result.hpp>

namespace sparq::hal
{
    /// @brief A pin that measures a voltage.
    class IAnalogInputPin : NonCopyable
    {
    public:

        /// @brief Reads the measured voltage at the pin.
        /// @return The voltage at the pin, already corrected with the chip's calibration data.
        [[nodiscard]] virtual Result<int> readVoltageInMillivolts() = 0;

    protected:

        /// @brief Only the platform implementation can destroy the pin.
        ~IAnalogInputPin() = default;
    };
}
