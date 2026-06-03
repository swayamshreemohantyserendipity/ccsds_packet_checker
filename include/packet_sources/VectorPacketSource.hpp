#pragma once
#include "IPacketSource.hpp"
#include <vector>

/**
 * @brief Provides packet data directly from a byte vector.
 *
 * A concrete implementation of IPacketSource that holds packet
 * data in memory as a raw std::vector of bytes. Useful for direct
 * byte array tests or when data is already extracted.
 */
class VectorPacketSource : public IPacketSource
{
private:
    std::vector<uint8_t> m_data; // Internal storage for packet bytes

public:
    /**
     * @brief Constructor that initializes the source with a given vector.
     * @param packet The raw bytes of the packet.
     */
    explicit VectorPacketSource(const std::vector<uint8_t> &packet) : m_data(packet) {}

    /**
     * @brief Returns the stored packet data.
     */
    std::vector<uint8_t> getPacketData() const override
    {
        return m_data;
    }
};
