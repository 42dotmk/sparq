///
/// @file Vector3.hpp
/// @brief Three-dimensional vector used for inertial measurements.
///

#pragma once

namespace sparq
{
    /// @brief Three values along the axes of the vehicle: x points forward, y points right, z points down.
    struct Vector3
    {
        float x{ 0.0F };   ///< Value on the forward axis.
        float y{ 0.0F };   ///< Value on the right axis.
        float z{ 0.0F };   ///< Value on the down axis.
    };
}
