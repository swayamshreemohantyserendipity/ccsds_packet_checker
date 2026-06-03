#include "Crc16Ccitt.hpp"

uint16_t Crc16Ccitt::table[256];
bool Crc16Ccitt::initialized = false;

// Generates the CRC lookup table. We use a table for performance
// so we process a full byte per iteration instead of just one bit.
void Crc16Ccitt::initTable()
{
    if (initialized)
        return; // Only initialize once

    for (int i = 0; i < 256; i++)
    {
        uint16_t crc = 0;
        uint16_t c = (static_cast<uint16_t>(i)) << 8; // Shift byte to the MSB position

        // Process all 8 bits of the byte
        for (int j = 0; j < 8; j++)
        {

            // If the MSB is 1, shift left and XOR with the CCITT polynomial (0x1021).
            // 0x1021 represents the polynomial: X^16 + X^12 + X^5 + 1
            // (The X^16 bit is implicitly handled by the shift operations out of the 16-bit register)
            if ((crc ^ c) & 0x8000)
            {
                crc = (crc << 1) ^ 0x1021;
            }
            else // Otherwise, just shift left
            {
                crc = crc << 1;
            }
            c = c << 1; // Move to the next bit
        }
        table[i] = crc;
    }
    initialized = true;
}

uint16_t Crc16Ccitt::compute(const uint8_t *data, size_t length)
{
    initTable(); // Ensure the lookup table is ready

    uint16_t crc = 0xFFFF; // CCITT standard typically starts with an initial value of 0xFFFF

    for (size_t index = 0; index < length; index++)
    {
        uint16_t c = data[index];
        // XOR the top byte of the CRC with the current data byte
        uint16_t tmp = (crc >> 8) ^ c;
        // Shift CRC left by 8 and XOR with the precomputed value from the table
        crc = (crc << 8) ^ table[tmp & 0xFF];
    }

    return crc ^ 0x0000; // Final XOR (0x0000 means no change)
}
