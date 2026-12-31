#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)

// 0x00552ad4 UdpMisc::GetValue24
unsigned int UdpLibrary::UdpMisc::GetValue24(const void* p)
{
    return (((const unsigned char*)p)[0] << 16) | (((const unsigned char*)p)[1] << 8) | ((const unsigned char*)p)[2];
}
