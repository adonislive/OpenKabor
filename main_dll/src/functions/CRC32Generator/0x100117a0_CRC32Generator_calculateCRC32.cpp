#include "CRC32Generator.h"

// 0x100117a0 -- carries a CRC-32 on over byteLength more bytes; crcValue is the result for the bytes before them, 0 at the start. The polynomial is
// 0x04c11db7, highest bit first, with nothing inverted at the start or the end: a different CRC-32 from that of zlib and .zip files. The same code as
// eqgfx 0x10085760.
unsigned int CRC32Generator::calculateCRC32(unsigned int crcValue, const unsigned char* byteData, unsigned int byteLength) const
{
    while (byteLength > 0) {
        unsigned int index = (crcValue >> 24) ^ *byteData++;
        crcValue = (crcValue << 8) ^ _crcTable[index];   // 0x100576f4
        byteLength--;
    }
    return crcValue;
}
