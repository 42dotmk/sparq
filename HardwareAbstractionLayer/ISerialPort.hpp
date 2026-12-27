///
/// @file ISerialPort.hpp
/// @brief Interface for a serial connection such as a UART.
///

#pragma once

#include <sparq/Common/ByteBuffer.hpp>
#include <sparq/Common/NonCopyable.hpp>
#include <sparq/Common/Result.hpp>

#include <chrono>
#include <cstdint>
#include <span>

namespace sparq::hal
{
    /// @brief A serial connection (UART), for example to a radio receiver or to a PC.
    class ISerialPort : NonCopyable
    {
    public:

        /// @brief The bytes that one read() returns.
        using ReceivedBytes = ByteBuffer<64>;

        /// @brief Waits until at least one byte arrives or the time is up.
        ///
        /// When more bytes are waiting than ReceivedBytes can hold, the next read() returns the rest.
        ///
        /// @param timeout Maximum time to wait for data.
        /// @return The received bytes, or an error if the port failed. Empty when nothing arrived in time.
        [[nodiscard]] virtual Result<ReceivedBytes> read(std::chrono::milliseconds timeout) = 0;

        /// @brief Sends bytes over the serial connection.
        /// @param data The bytes to send.
        /// @return Success when all bytes were sent.
        [[nodiscard]] virtual Result<void> write(std::span<std::uint8_t const> data) = 0;

    protected:

        /// @brief Only the platform implementation can destroy the port.
        ~ISerialPort() = default;
    };
}
