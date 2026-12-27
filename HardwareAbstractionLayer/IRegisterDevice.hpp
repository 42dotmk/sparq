///
/// @file IRegisterDevice.hpp
/// @brief Interface for a chip that is controlled through numbered registers.
///

#pragma once

#include <sparq/Common/NonCopyable.hpp>
#include <sparq/Common/Result.hpp>

#include <cstdint>
#include <span>

namespace sparq::hal
{
    /// @brief A chip that is controlled through numbered registers.
    ///
    /// Whether it hangs on I2C or SPI does not matter here.
    class IRegisterDevice : NonCopyable
    {
    public:

        /// @brief Reads neighboring registers in one go, as many as fit into the destination.
        /// @param firstRegister The register address to start reading from.
        /// @param destination Buffer that receives the register values.
        /// @return Success when every requested register was read.
        [[nodiscard]] virtual Result<void>
        readRegisters(std::uint8_t firstRegister, std::span<std::uint8_t> destination) = 0;

        /// @brief Writes one register.
        /// @param registerAddress The register address to write.
        /// @param newValue The value to store in the register.
        /// @return Success when the register was written.
        [[nodiscard]] virtual Result<void> writeRegister(std::uint8_t registerAddress, std::uint8_t newValue) = 0;

    protected:

        /// @brief Only the platform implementation can destroy the device.
        ~IRegisterDevice() = default;
    };
}
