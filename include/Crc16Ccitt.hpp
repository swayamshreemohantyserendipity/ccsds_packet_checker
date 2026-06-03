#pragma once
#include <cstdint>
#include <cstddef>

/**
 * @brief Handles CRC16-CCITT calculations.
 *
 * Computes the 16-bit Cyclic Redundancy Check (CRC) using the CCITT polynomial
 * 0x1021 (which represents X^16 + X^12 + X^5 + 1). Used extensively in space protocols
 * like CCSDS to detect transmission errors.
 */
class Crc16Ccitt
{
private:
    static uint16_t table[256]; // Precomputed lookup table for fast processing
    static bool initialized;    // Flag to ensure the table is only initialized once

    /**
     * @brief Generates the 256-element lookup table based on the 0x1021 polynomial.
     */
    static void initTable();

public:
    /**
     * @brief Computes the CRC16-CCITT for a given byte buffer.
     * @param data Pointer to the byte buffer.
     * @param length Number of bytes to compute over.
     * @return The 16-bit computed CRC value.
     */
    static uint16_t compute(const uint8_t *data, size_t length);
};
