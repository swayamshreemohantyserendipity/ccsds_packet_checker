#pragma once
#include "IPacketSource.hpp"
#include <string>
#include <stdexcept>
#include <cstdlib>

/**
 * @brief Provides packet data converted from a hexadecimal string.
 *
 * A concrete implementation of IPacketSource that takes a continuous
 * hex string (e.g. "0442A9...") and converts it into raw bytes on demand.
 */
class HexPacketSource : public IPacketSource
{
private:
    std::string m_hexData; // Hexadecimal string representation of the packet

public:
    /**
     * @brief Constructor that initializes the source with a given hex string.
     * @param hex The hexadecimal string to be parsed.
     */
    explicit HexPacketSource(const std::string &hex) : m_hexData(hex) {}

    /**
     * @brief Converts the hex string to a byte vector and returns it.
     */
    std::vector<uint8_t> getPacketData() const override
    {
        std::vector<uint8_t> bytes;
        // Process 2 characters at a time, representing a single byte (0x00 to 0xFF)
        for (size_t i = 0; i < m_hexData.length(); i += 2)
        {
            std::string byteString = m_hexData.substr(i, 2);
            // Convert the 2-char hex string to an actual integer byte
            uint8_t byte = static_cast<uint8_t>(strtol(byteString.c_str(), nullptr, 16));
            bytes.push_back(byte);
        }
        return bytes;
    }
};
