///
/// @file ErrorCode.hpp
/// @brief Error code values returned by sparq operations and helpers to describe them.
///

#pragma once

#include <cstdint>

namespace sparq
{
    /// @brief Every way a sparq operation can fail.
    ///
    /// The numeric values are stable: add new codes at the end and never renumber.
    enum class ErrorCode : std::uint8_t
    {
        Unknown = 1,            ///< The platform failed and sparq has no better name for the reason.
        InvalidArgument = 2,    ///< A parameter is outside its documented range.
        NotReady = 3,           ///< Used before initialize() succeeded.
        NotSupported = 4,       ///< This chip or this build cannot do it.
        Busy = 5,               ///< The device or bus is in use.
        Timeout = 6,            ///< No answer within the allowed time.
        NoAcknowledge = 7,      ///< Nothing answered at this bus address: check the wiring and the address.
        UnexpectedDevice = 8,   ///< Something answered, but it is not the expected chip.
        ChecksumMismatch = 9,   ///< The data arrived damaged.
        BufferTooSmall = 10,    ///< The caller's buffer cannot hold the result.
        NotFound = 11,          ///< No such key, file or device.
        StorageFull = 12,       ///< No space left in non-volatile storage.
    };

    /// @brief Returns a short description for log messages.
    /// @param code The error code to describe.
    /// @return A short human-readable description. Never null.
    [[nodiscard]] char const* describe(ErrorCode code) noexcept;
}
