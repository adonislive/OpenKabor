#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)

// 0x00553d1b UdpMisc::PutValue24
// cdecl, 2 args. Writes 24-bit big-endian value + returns 3
// ============================================================
// 0x00553d1b
int UdpLibrary::UdpMisc::PutValue24(void* dest, unsigned int value)
{
    ((unsigned char*)dest)[0] = (unsigned char)(value >> 16);
    ((unsigned char*)dest)[1] = (unsigned char)(value >> 8);
    ((unsigned char*)dest)[2] = (unsigned char)value;
    return 3;
}
