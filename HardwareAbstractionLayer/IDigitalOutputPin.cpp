///
/// @file IDigitalOutputPin.cpp
/// @brief Behavior that every digital output pin shares.
///

#include <sparq/HardwareAbstractionLayer/IDigitalOutputPin.hpp>

namespace sparq::hal
{
    void IDigitalOutputPin::toggleLogicalState() noexcept
    {
        if (this->getLogicalState() == LogicalState::Active)
        {
            this->setLogicalState(LogicalState::Inactive);
        }
        else
        {
            this->setLogicalState(LogicalState::Active);
        }
    }
}
