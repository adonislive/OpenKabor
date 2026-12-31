// 0x10085740 CRC32Generator::generateCRC32: the CRC-32 of `len` bytes, starting from 0 (calculateCRC32 0x10085760).
// SharedString::_updateTag 0x10082d10 works out a string's tag with it.
#include "CRC32Generator.h"

int CRC32Generator::generateCRC32(const unsigned char* data, unsigned int len) const   // 0x10085740
{
    return calculateCRC32(0, data, len);
}
