///
/// @file ByteBuffer.hpp
/// @brief A block of bytes that is returned by value and needs no heap.
///

#pragma once

#include <sparq/Common/Result.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace sparq
{
    /// @brief Holds between zero and MaximumSize bytes inside the object itself.
    ///
    /// @tparam MaximumSize The most bytes it can hold. Every object reserves this much memory.
    template <std::size_t MaximumSize>
    class ByteBuffer
    {
    public:

        /// @brief The most bytes this buffer can hold.
        static constexpr std::size_t MAX_SIZE = MaximumSize;

        /// @brief Creates an empty buffer.
        ByteBuffer() = default;

        /// @brief Creates a buffer that holds a copy of the given bytes.
        /// @param source The bytes to copy.
        /// @return The filled buffer, or ErrorCode::BufferTooSmall when there are more than MAX_SIZE bytes.
        [[nodiscard]] static Result<ByteBuffer> copyOf(std::span<std::uint8_t const> source) noexcept
        {
            if (source.size() > MAX_SIZE)
            {
                return std::unexpected{ ErrorCode::BufferTooSmall };
            }

            ByteBuffer buffer;
            std::ranges::copy(source, buffer.storage.begin());
            buffer.size = source.size();
            return buffer;
        }

        /// @brief Gives access to the bytes.
        /// @return The bytes in use. They are valid only as long as this buffer exists.
        [[nodiscard]] std::span<std::uint8_t const> getBytes() const noexcept
        {
            return std::span{ this->storage }.first(this->size);
        }

        /// @brief Tells whether the buffer holds no bytes.
        /// @return true when there are no bytes.
        [[nodiscard]] bool isEmpty() const noexcept
        {
            return this->size == 0;
        }

    private:

        std::array<std::uint8_t, MaximumSize> storage{};
        std::size_t size{ 0 };
    };
}
