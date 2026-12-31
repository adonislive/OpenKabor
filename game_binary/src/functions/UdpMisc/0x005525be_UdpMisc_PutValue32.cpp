#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)

// 0x005525be UdpMisc::PutValue32 (2003; our earlier name writeInt32WithValue)
// cdecl, 2 args: (void* buffer, unsigned int value)
// Writes 4 bytes big-endian with pointer increment, returns 4
// 0x005525be
int UdpLibrary::UdpMisc::PutValue32(void* buffer, unsigned int value)
{
    unsigned char* buf = (unsigned char*)buffer;
    *buf = (unsigned char)(value >> 24);
    buf++;
    *buf = (unsigned char)(value >> 16);
    buf++;
    *buf = (unsigned char)(value >> 8);
    buf[1] = (unsigned char)value;
    return 4;
}
