///
/// @file IDigitalInputPin.hpp
/// @brief Interface for a digital input pin that reads a logical state.
///

#pragma once

#include <sparq/Common/NonCopyable.hpp>
#include <sparq/Common/Types.hpp>

namespace sparq::hal
{
    /// @brief A pin the program reads, for example a button.
    class IDigitalInputPin : NonCopyable
    {
    public:

        /// @brief Reads the logical state of the pin.
        /// @return Active when the pin is on from the program's point of view, otherwise Inactive.
        [[nodiscard]] virtual LogicalState getLogicalState() const noexcept = 0;

    protected:

        /// @brief Only the platform implementation can destroy the pin.
        ~IDigitalInputPin() = default;
    };
}
