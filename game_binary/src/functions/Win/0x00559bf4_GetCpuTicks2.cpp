// 0x00559bf4 GetCpuTicks2
// An unsigned __int64 shift, so no SAR sign-extension.

#include "Rdtsc.h"

extern "C" int g_0x008092c8;

__int64 __cdecl GetCpuTicks2()   // 0x00559bf4
{
    __int64 t = 0;
    RDTSC_READ(t);
    unsigned int low  = (unsigned int)t;
    unsigned int high = (unsigned int)((unsigned __int64)t >> 32);
    __int64 tsc = ((__int64)high << 32) | (__int64)low;
    return tsc - *(__int64*)&g_0x008092c8;
}
