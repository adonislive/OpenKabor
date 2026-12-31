
// 0x00568620 CRC32Generator::generateCRC32 (Mac's Crc32.o; our earlier name EQ_class::createStringFromBytes)
// Source shape: a member function that wraps a member-function call -> EDX as 2nd reg
// PUSH len, PUSH data, PUSH 0, CALL calculateCRC32, RET 8

#pragma optimize("t", on)

unsigned int __stdcall calculateCRC32(unsigned int crcValue, unsigned char* byteData, unsigned int byteLength);   // the definer's declaration (?calculateCRC32@@YGIIPAEI@Z, 0x00568640)

class CRC32Generator {
public:
    int generateCRC32(const unsigned char* data, unsigned int len) const;   // 0x00568620
};

int CRC32Generator::generateCRC32(const unsigned char* data, unsigned int len) const   // 0x00568620
{
    union { unsigned int (__stdcall* f)(unsigned int, unsigned char*, unsigned int); int (CRC32Generator::*m)(int, const unsigned char*, unsigned int) const; } u;   // 0x00568640: the definer's stdcall free function, called with this in ECX as before
    u.f = &::calculateCRC32;   // 0x00568640
    return (this->*u.m)(0, data, len);
}
