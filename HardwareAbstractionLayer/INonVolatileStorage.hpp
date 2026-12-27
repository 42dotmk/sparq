///
/// @file INonVolatileStorage.hpp
/// @brief Interface for small named values that survive a power loss.
///

#pragma once

#include <sparq/Common/ByteBuffer.hpp>
#include <sparq/Common/NonCopyable.hpp>
#include <sparq/Common/Result.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace sparq::hal
{
    /// @brief Small named values that survive a power loss, for example calibration data.
    class INonVolatileStorage : NonCopyable
    {
    public:

        /// @brief Maximum number of characters allowed in a key.
        static constexpr std::size_t MAX_KEY_LENGTH = 15;

        /// @brief One saved value. It can hold the largest value that save() accepts.
        using StoredValue = ByteBuffer<256>;

        /// @brief Loads a previously saved value.
        /// @param key The name the value was saved under.
        /// @return The stored value, or ErrorCode::NotFound when the key was never saved.
        [[nodiscard]] virtual Result<StoredValue> load(std::string_view key) = 0;

        /// @brief Saves a value under a key.
        /// @param key The name to save the value under.
        /// @param data The bytes to save, at most StoredValue::MAX_SIZE.
        /// @return Success when the data is safe against a power loss, or ErrorCode::InvalidArgument when it is
        ///         too large.
        [[nodiscard]] virtual Result<void> save(std::string_view key, std::span<std::uint8_t const> data) = 0;

        /// @brief Removes a saved value.
        /// @param key The name of the value to remove.
        /// @return Success when the value is gone, or ErrorCode::NotFound when it was never saved.
        [[nodiscard]] virtual Result<void> erase(std::string_view key) = 0;

    protected:

        /// @brief Only the platform implementation can destroy the storage.
        ~INonVolatileStorage() = default;
    };
}
