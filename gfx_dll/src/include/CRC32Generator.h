// CRC32Generator.h -- the same code as eqgame's functions/CRC32Generator (0x00568620, 0x00568640).
#ifndef CRC32GENERATOR_H
#define CRC32GENERATOR_H

class CRC32Generator {
public:
    int generateCRC32(const unsigned char* data, unsigned int len) const;                                               // 0x10085740
    unsigned int calculateCRC32(unsigned int crcValue, const unsigned char* byteData, unsigned int byteLength) const;   // 0x10085760

    static unsigned int _crcTable[256];     // 0x100fafe4 what to mix in for each value of a byte; the name is the Mac client's
};

#endif
