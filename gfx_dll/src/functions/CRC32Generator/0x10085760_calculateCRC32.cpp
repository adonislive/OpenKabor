// 0x10085760 CRC32Generator::calculateCRC32: carries a CRC-32 on over `byteLength` more bytes; crcValue is what came out for the bytes before
// them, 0 at the start. Polynomial 0x04c11db7, highest bit first, with nothing inverted at the start or the end: another CRC-32 than the
// one of zlib and .zip files.
#include "CRC32Generator.h"

unsigned int CRC32Generator::calculateCRC32(unsigned int crcValue, const unsigned char* byteData, unsigned int byteLength) const   // 0x10085760
{
    while (byteLength > 0) {
        unsigned int index = (crcValue >> 24) ^ *byteData++;
        crcValue = (crcValue << 8) ^ _crcTable[index];
        byteLength--;
    }
    return crcValue;
}
