#include "CCSDSPacketValidator.hpp"
#include "Crc16Ccitt.hpp"

bool CCSDSPacketValidator::validate(const IPacketSource &source)
{
    // Retrieve the packet byte stream from whatever abstract source was provided
    std::vector<uint8_t> packetBytes = source.getPacketData();

    // The absolute minimum size of a CCSDS TM Transfer frame is 8 bytes
    // (6 bytes for the Primary Header + 2 bytes for the CRC trailer).
    if (packetBytes.size() < 8)
        return false;

    size_t frameLength = packetBytes.size();

    // Compute the CRC for the entire packet EXCEPT the last 2 bytes (which are the transmitted CRC itself)
    uint16_t computedCrc = Crc16Ccitt::compute(packetBytes.data(), frameLength - 2);

    // Read the transmitted CRC from the last 2 bytes (Big-Endian format)
    uint16_t transmittedCrc = (packetBytes[frameLength - 2] << 8) | packetBytes[frameLength - 1];

    // The packet is valid if the CRC we calculated perfectly matches the CRC that was transmitted
    return computedCrc == transmittedCrc;
}
