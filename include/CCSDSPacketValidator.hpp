#pragma once
#include <cstdint>
#include "packet_sources/IPacketSource.hpp"

/**
 * @brief Handles logic to validate CCSDS packet CRCs.
 *
 * The Consultative Committee for Space Data Systems (CCSDS) standard
 * uses CRC16-CCITT to ensure space packet integrity. This class handles
 * extracting the data and validating its checksum.
 */
class CCSDSPacketValidator
{
public:
    /**
     * @brief Validates a CCSDS TM Transfer Frame using a provided source.
     * @param source The packet data source abstraction.
     * @return True if valid (CRC matches the payload), false otherwise.
     */
    static bool validate(const IPacketSource &source);
};
