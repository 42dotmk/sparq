///
/// @file IInertialSensor.hpp
/// @brief Interface for an inertial sensor that measures acceleration and rotation.
///

#pragma once

#include <sparq/Common/NonCopyable.hpp>
#include <sparq/Common/Result.hpp>
#include <sparq/Common/Vector3.hpp>

namespace sparq::hal
{
    /// @brief One measurement of how the vehicle moves.
    ///
    /// Standing level and still, the acceleration is (0, 0, -9.81).
    struct InertialSample
    {
        Vector3 accelerationInMetersPerSecondSquared;   ///< Linear acceleration along each vehicle axis.
        Vector3 angularVelocityInDegreesPerSecond;      ///< Rotation rate around each vehicle axis.
    };

    /// @brief Measures acceleration and rotation (an inertial measurement unit, IMU).
    class IInertialSensor : NonCopyable
    {
    public:

        /// @brief Reads one measurement from the sensor.
        /// @return The measured acceleration and angular velocity, or an error if the sensor cannot be read.
        [[nodiscard]] virtual Result<InertialSample> readSample() = 0;

    protected:

        /// @brief Only the platform implementation can destroy the sensor.
        ~IInertialSensor() = default;
    };
}
