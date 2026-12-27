///
/// @file Result.hpp
/// @brief Result type that holds either a value or an ErrorCode.
///

#pragma once

#include <sparq/Common/ErrorCode.hpp>

#include <expected>

namespace sparq
{
    /// @brief The outcome of an operation that can fail: either a value or an ErrorCode.
    ///
    /// @tparam Value The type held on success. The default `void` means the operation has no return value.
    ///
    /// @code
    /// Result<int> const voltage = batteryPin.readVoltageInMillivolts();
    /// if (!voltage)
    /// {
    ///     return std::unexpected{ voltage.error() };   // pass the problem to the caller
    /// }
    /// useVoltage(*voltage);
    /// @endcode
    template <typename Value = void>
    using Result = std::expected<Value, ErrorCode>;
}
