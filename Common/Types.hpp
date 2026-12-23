///
/// @file Types.hpp
/// @brief Basic electrical and logical state types shared by pins and drivers.
///

#pragma once

#include <cstdint>

namespace sparq
{
    /// @brief What a pin means to the program: an LED that is on is Active, whatever voltage that takes.
    enum class LogicalState : std::uint8_t
    {
        Inactive,   ///< The connected part is off from the program's point of view.
        Active,     ///< The connected part is on from the program's point of view.
    };

    /// @brief The voltage on a pin: Low is close to 0 V, High is close to the supply voltage.
    enum class ElectricalLevel : std::uint8_t
    {
        Low,    ///< A voltage close to 0 V.
        High,   ///< A voltage close to the supply voltage.
    };
}
