// CRC32Generator.h -- the CRC-32 by which the pack-file code finds names. The same code as eqgfx's (0x10085740, 0x10085760) and eqgame's (0x00568620,
// 0x00568640).
#ifndef CRC32GENERATOR_H
#define CRC32GENERATOR_H

class CRC32Generator {
public:
    int generateCRC32(const unsigned char* data, unsigned int len) const;                                               // 0x10011780
    unsigned int calculateCRC32(unsigned int crcValue, const unsigned char* byteData, unsigned int byteLength) const;   // 0x100117a0

    static unsigned int _crcTable[256];     // 0x100576f4  what to mix in for each value of a byte
};

#endif
