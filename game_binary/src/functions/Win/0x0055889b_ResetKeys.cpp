#include "EQMisc.h"

// 0x0055889b ResetKeys
// Zeroes SHIFT/CTRL/CAPS/NUM/ALT pressed flags
extern int g_0x0080932c; extern int g_0x00809328; extern int g_0x00809324; extern int g_0x00809320; extern int g_0x0080931c;  // g_0x0080931c was extern "C" (g_0x00809320 was extern "C") (g_0x00809324 was extern "C") (g_0x00809328 was extern "C") (g_0x0080932c was extern "C")
void __cdecl ResetKeys()   // 0x0055889b
{
    int z = 0;
    g_0x0080931c = z;
    g_0x00809320 = z;
    g_0x00809324 = z;
    g_0x00809328 = z;
    g_0x0080932c = z;
}
