///
/// @file IWatchdog.hpp
/// @brief Interface for a watchdog that restarts the chip when the program hangs.
///

#pragma once

#include <sparq/Common/NonCopyable.hpp>

namespace sparq::hal
{
    /// @brief Restarts the chip when the program hangs, that is, when nobody calls feed() for too long.
    class IWatchdog : NonCopyable
    {
    public:

        /// @brief Tells the watchdog that the program is still running.
        virtual void feed() noexcept = 0;

    protected:

        /// @brief Only the platform implementation can destroy the watchdog.
        ~IWatchdog() = default;
    };
}
