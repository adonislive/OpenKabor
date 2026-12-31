#include "CRC32Generator.h"

// 0x10011780 -- the CRC-32 of len bytes, starting from 0. The same code as eqgfx 0x10085740.
int CRC32Generator::generateCRC32(const unsigned char* data, unsigned int len) const
{
    return calculateCRC32(0, data, len);
}
