///
/// @file NonCopyable.hpp
/// @brief Base class that prevents copying of hardware and long-lived objects.
///

#pragma once

namespace sparq
{
    /// @brief Base class for things that exist only once, such as a pin or a motor.
    ///
    /// Copying them would be a mistake, so both copy operations are deleted.
    class NonCopyable
    {
    public:

        /// @brief Copy construction is not allowed.
        NonCopyable(NonCopyable const&) = delete;
        /// @brief Copy assignment is not allowed.
        NonCopyable& operator=(NonCopyable const&) = delete;

    protected:

        /// @brief Only derived classes can construct the base.
        NonCopyable() = default;
        /// @brief Only derived classes can destroy the base.
        ~NonCopyable() = default;
    };
}
