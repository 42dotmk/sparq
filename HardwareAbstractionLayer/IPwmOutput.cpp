///
/// @file IPwmOutput.cpp
/// @brief Behavior that every PWM output shares.
///

#include <sparq/HardwareAbstractionLayer/IPwmOutput.hpp>

#include <algorithm>
#include <cstdint>

namespace sparq::hal
{
    void IPwmOutput::setDutyCyclePercent(float newDutyCyclePercent) noexcept
    {
        float const limited = std::clamp(newDutyCyclePercent, 0.0F, 100.0F);
        float const pulseWidth = static_cast<float>(this->getPeriod().count()) * limited / 100.0F;
        this->setPulseWidth(std::chrono::nanoseconds{ static_cast<std::int64_t>(pulseWidth) });
    }
}
