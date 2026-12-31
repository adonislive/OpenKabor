#include "EQMisc.h"   // g_i64CPUTicksPerMillisecond
__int64 __cdecl GetCpuTicks2();   // the definer's name (0x00559bf4_GetCpuTicks2.cpp)

// 0x004f35c7 EqGetTime64
// The 64-bit EqGetTime: EqGetTime 0x004f35e0 returns this value cut to int. PPC's symbol in this slot is SteveGetTime(), a
// person's name, kept as a note; Mac has neither. The file name had the address after the prefix.
__int64 EqGetTime64() {   // 0x004f35c7
    return GetCpuTicks2() / g_i64CPUTicksPerMillisecond;  // 0x00559bf4
}
