#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)

// 0x00553339 UdpMisc::PutValue64
// __cdecl, writes 64-bit value in big-endian, returns 8
// EBP frame (#pragma y off), running pointer

#pragma optimize("y", off)

// 0x00553339
int UdpLibrary::UdpMisc::PutValue64(void* buf, __int64 value)
{
    *(char*)buf = (char)(value >> 56);
    char* p = (char*)buf + 1;
    *p = (char)(value >> 48);
    p++;
    *p = (char)(value >> 40);
    p++;
    *p = (char)(value >> 32);
    p++;
    *p = (char)(value >> 24);
    p++;
    *p = (char)(value >> 16);
    p++;
    *p = (char)(value >> 8);
    p[1] = (char)value;
    return 8;
}
#pragma optimize("y", on)
