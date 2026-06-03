#pragma once
#include <vector>
#include <cstdint>

/**
 * @brief Abstract interface for providing packet data.
 * Adheres to the Dependency Inversion Principle (DIP).
 *
 * This interface allows the validation logic to be completely decoupled
 * from how the packet data is actually stored or generated (e.g., raw vector,
 * hex string, network socket, or file).
 */
class IPacketSource
{
public:
    virtual ~IPacketSource() = default;

    /**
     * @brief Retrieves the raw packet bytes.
     * @return A vector of bytes representing the packet.
     */
    virtual std::vector<uint8_t> getPacketData() const = 0;
};
