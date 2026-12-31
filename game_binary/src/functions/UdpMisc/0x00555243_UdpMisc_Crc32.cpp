#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)
extern int g_0x00623188[]; // CRC table (256 entries)

// 0x00555243 UdpMisc::Crc32 (Mac, PPC, 2003; our earlier name MemChecker0, MMOBUGS's name for its hook here, eqgame.h:30 __MemChecker0)

#pragma optimize("ty", off)
// 0x00555243
unsigned long UdpLibrary::UdpMisc::Crc32(const void* data, int length, int crc)
{
    const unsigned char* p = (const unsigned char*)&crc;
    int acc;
    acc = g_0x00623188[(unsigned char)~p[0]] ^ 0x00FFFFFF;
    acc = g_0x00623188[(acc & 0xFF) ^ p[1]] ^ ((acc >> 8) & 0x00FFFFFF);
    acc = g_0x00623188[(acc & 0xFF) ^ p[2]] ^ ((acc >> 8) & 0x00FFFFFF);
    acc = g_0x00623188[(acc & 0xFF) ^ p[3]] ^ ((acc >> 8) & 0x00FFFFFF);
    const unsigned char* end = (const unsigned char*)data + length;
    p = (const unsigned char*)data;
    while (p < end) {
        acc = g_0x00623188[(acc & 0xFF) ^ *p] ^ ((acc >> 8) & 0x00FFFFFF);
        p++;
    }
    return ~acc;
}
#pragma optimize("", on)
