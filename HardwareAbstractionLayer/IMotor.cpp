///
/// @file IMotor.cpp
/// @brief Behavior that every motor shares.
///

#include <sparq/HardwareAbstractionLayer/IMotor.hpp>

namespace sparq::hal
{
    void IMotor::stop() noexcept
    {
        this->setThrottlePercent(0.0F);
    }
}
