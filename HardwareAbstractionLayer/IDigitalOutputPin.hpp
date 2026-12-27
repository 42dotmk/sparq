///
/// @file IDigitalOutputPin.hpp
/// @brief Interface for a digital output pin that switches a part on and off.
///

#pragma once

#include <sparq/Common/NonCopyable.hpp>
#include <sparq/Common/Types.hpp>

namespace sparq::hal
{
    /// @brief A pin the program switches on and off, for example an LED.
    ///
    /// The board initializes the pin before anyone receives this interface, so every call here always works.
    class IDigitalOutputPin : NonCopyable
    {
    public:

        /// @brief Sets the logical state of the pin.
        /// @param newState Active switches the connected part on; Inactive switches it off.
        virtual void setLogicalState(LogicalState newState) noexcept = 0;

        /// @brief Reads the logical state of the pin.
        /// @return Active when the pin is on from the program's point of view, otherwise Inactive.
        [[nodiscard]] virtual LogicalState getLogicalState() const noexcept = 0;

        /// @brief Switches Active to Inactive and Inactive to Active.
        void toggleLogicalState() noexcept;

    protected:

        /// @brief Not virtual on purpose: nobody deletes hardware, and a virtual destructor would link the heap
        ///        into the firmware.
        ~IDigitalOutputPin() = default;
    };
}
