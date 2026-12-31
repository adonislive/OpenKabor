#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)

// 0x005533b6 UdpMisc::GetValue64
// Unrolled: each iteration calls __allshl(r, 8) then ORs in next byte

// 0x005533b6
__int64 UdpLibrary::UdpMisc::GetValue64(const void* bytes)
{
    unsigned __int64 r = 0;
    r = (r << 8) | ((const unsigned char*)bytes)[0];
    r = (r << 8) | ((const unsigned char*)bytes)[1];
    r = (r << 8) | ((const unsigned char*)bytes)[2];
    r = (r << 8) | ((const unsigned char*)bytes)[3];
    r = (r << 8) | ((const unsigned char*)bytes)[4];
    r = (r << 8) | ((const unsigned char*)bytes)[5];
    r = (r << 8) | ((const unsigned char*)bytes)[6];
    r = (r << 8) | ((const unsigned char*)bytes)[7];
    return r;
}
