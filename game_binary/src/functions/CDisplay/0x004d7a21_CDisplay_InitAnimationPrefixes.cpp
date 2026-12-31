#include "CDisplay.h"
#include <string.h>  // strcpy (the real C runtime header)

extern "C" char g_0x0062ffe0[];

// 0x004d7a21 CDisplay_InitAnimationPrefixes
// Mac (__ZN8CDisplay21InitAnimationPrefixesEv) and PPC (InitAnimationPrefixes__8CDisplayFv) name it, with the same signature;
// ours was initializeHotkeyLabels. It fills AnimationLabels[0x4F] with the animation prefixes "C01", "C02", ... The file
// had no label line.
void CDisplay::InitAnimationPrefixes()   // 0x004d7a21
{
    int i = 0;
    do {
        switch (i) {
            case 0x00: strcpy(AnimationLabels[0x00], g_0x0062ffe0); continue;  // 0x005c63c0
            case 0x01: strcpy(AnimationLabels[0x01], "C01"); continue;  // 0x005c63c0; 0x0060901c
            case 0x02: strcpy(AnimationLabels[0x02], "C02"); continue;  // 0x005c63c0; 0x00609018
            case 0x03: strcpy(AnimationLabels[0x03], "C03"); continue;  // 0x005c63c0; 0x00609014
            case 0x04: strcpy(AnimationLabels[0x04], "C04"); continue;  // 0x005c63c0; 0x00609010
            case 0x05: strcpy(AnimationLabels[0x05], "C05"); continue;  // 0x005c63c0; 0x0060900c
            case 0x06: strcpy(AnimationLabels[0x06], "C06"); continue;  // 0x005c63c0; 0x00609008
            case 0x07: strcpy(AnimationLabels[0x07], "C07"); continue;  // 0x005c63c0; 0x00609004
            case 0x08: strcpy(AnimationLabels[0x08], "C08"); continue;  // 0x005c63c0; 0x00609000
            case 0x09: strcpy(AnimationLabels[0x09], "C09"); continue;  // 0x005c63c0; 0x00608ffc
            case 0x0a: strcpy(AnimationLabels[0x0a], "C10"); continue;  // 0x005c63c0; 0x00608ff8
            case 0x0b: strcpy(AnimationLabels[0x0b], "C11"); continue;  // 0x005c63c0; 0x00608ff4
            case 0x0c: strcpy(AnimationLabels[0x0c], "D01"); continue;  // 0x005c63c0; 0x00608ff0
            case 0x0d: strcpy(AnimationLabels[0x0d], "D02"); continue;  // 0x005c63c0; 0x00608fec
            case 0x0e: strcpy(AnimationLabels[0x0e], "D03"); continue;  // 0x005c63c0; 0x00608fe8
            case 0x0f: strcpy(AnimationLabels[0x0f], "D04"); continue;  // 0x005c63c0; 0x00608fe4
            case 0x10: strcpy(AnimationLabels[0x10], "D05"); continue;  // 0x005c63c0; 0x00608fe0
            case 0x11: strcpy(AnimationLabels[0x11], "L01"); continue;  // 0x005c63c0; 0x00608fdc
            case 0x12: strcpy(AnimationLabels[0x12], "L02"); continue;  // 0x005c63c0; 0x00608fd8
            case 0x13: strcpy(AnimationLabels[0x13], "L03"); continue;  // 0x005c63c0; 0x00608fd4
            case 0x14: strcpy(AnimationLabels[0x14], "L04"); continue;  // 0x005c63c0; 0x00608fd0
            case 0x15: strcpy(AnimationLabels[0x15], "L05"); continue;  // 0x005c63c0; 0x00608fcc
            case 0x16: strcpy(AnimationLabels[0x16], "L06"); continue;  // 0x005c63c0; 0x00608fc8
            case 0x17: strcpy(AnimationLabels[0x17], "L07"); continue;  // 0x005c63c0; 0x00608fc4
            case 0x18: strcpy(AnimationLabels[0x18], "L08"); continue;  // 0x005c63c0; 0x00608fc0
            case 0x19: strcpy(AnimationLabels[0x19], "L09"); continue;  // 0x005c63c0; 0x00608fbc
            case 0x4e: strcpy(AnimationLabels[0x4e], "L10"); continue;  // 0x005c63c0; 0x00608fb8
            case 0x4b: strcpy(AnimationLabels[0x4b], "L11"); continue;  // 0x005c63c0; 0x00608fb4
            case 0x4c: strcpy(AnimationLabels[0x4c], "L12"); continue;  // 0x005c63c0; 0x00608fb0
            case 0x1a: strcpy(AnimationLabels[0x1a], "O01"); continue;  // 0x005c63c0; 0x00608fac
            case 0x48: strcpy(AnimationLabels[0x48], "O02"); continue;  // 0x005c63c0; 0x00608fa8
            case 0x49: strcpy(AnimationLabels[0x49], "O03"); continue;  // 0x005c63c0; 0x00608fa4
            case 0x20: strcpy(AnimationLabels[0x20], "P01"); continue;  // 0x005c63c0; 0x00608fa0
            case 0x21: strcpy(AnimationLabels[0x21], "P02"); continue;  // 0x005c63c0; 0x00608f9c
            case 0x22: strcpy(AnimationLabels[0x22], "P03"); continue;  // 0x005c63c0; 0x00608f98
            case 0x23: strcpy(AnimationLabels[0x23], "P04"); continue;  // 0x005c63c0; 0x00608f94
            case 0x24: strcpy(AnimationLabels[0x24], "P05"); continue;  // 0x005c63c0; 0x00608f90
            case 0x25: strcpy(AnimationLabels[0x25], "P06"); continue;  // 0x005c63c0; 0x00608f8c
            case 0x26: strcpy(AnimationLabels[0x26], "P07"); continue;  // 0x005c63c0; 0x00608f88
            case 0x47: strcpy(AnimationLabels[0x47], "P08"); continue;  // 0x005c63c0; 0x00608f84
            case 0x4a: strcpy(AnimationLabels[0x4a], "P09"); continue;  // 0x005c63c0; 0x00608f80
            case 0x1b: strcpy(AnimationLabels[0x1b], "S01"); continue;  // 0x005c63c0; 0x00608f7c
            case 0x1c: strcpy(AnimationLabels[0x1c], "S02"); continue;  // 0x005c63c0; 0x00608f78
            case 0x1d: strcpy(AnimationLabels[0x1d], "S03"); continue;  // 0x005c63c0; 0x00608f74
            case 0x1e: strcpy(AnimationLabels[0x1e], "S04"); continue;  // 0x005c63c0; 0x00608f70
            case 0x1f: strcpy(AnimationLabels[0x1f], "S05"); continue;  // 0x005c63c0; 0x00608f6c
            case 0x30: strcpy(AnimationLabels[0x30], "S06"); continue;  // 0x005c63c0; 0x00608f68
            case 0x31: strcpy(AnimationLabels[0x31], "S07"); continue;  // 0x005c63c0; 0x00608f64
            case 0x32: strcpy(AnimationLabels[0x32], "S08"); continue;  // 0x005c63c0; 0x00608f60
            case 0x33: strcpy(AnimationLabels[0x33], "S09"); continue;  // 0x005c63c0; 0x00608f5c
            case 0x34: strcpy(AnimationLabels[0x34], "S10"); continue;  // 0x005c63c0; 0x00608f58
            case 0x35: strcpy(AnimationLabels[0x35], "S11"); continue;  // 0x005c63c0; 0x00608f54
            case 0x36: strcpy(AnimationLabels[0x36], "S12"); continue;  // 0x005c63c0; 0x00608f50
            case 0x37: strcpy(AnimationLabels[0x37], "S13"); continue;  // 0x005c63c0; 0x00608f4c
            case 0x38: strcpy(AnimationLabels[0x38], "S14"); continue;  // 0x005c63c0; 0x00608f48
            case 0x39: strcpy(AnimationLabels[0x39], "S15"); continue;  // 0x005c63c0; 0x00608f44
            case 0x3a: strcpy(AnimationLabels[0x3a], "S16"); continue;  // 0x005c63c0; 0x00608f40
            case 0x3b: strcpy(AnimationLabels[0x3b], "S17"); continue;  // 0x005c63c0; 0x00608f3c
            case 0x3c: strcpy(AnimationLabels[0x3c], "S18"); continue;  // 0x005c63c0; 0x00608f38
            case 0x3d: strcpy(AnimationLabels[0x3d], "S19"); continue;  // 0x005c63c0; 0x00608f34
            case 0x3e: strcpy(AnimationLabels[0x3e], "S20"); continue;  // 0x005c63c0; 0x00608f30
            case 0x3f: strcpy(AnimationLabels[0x3f], "S21"); continue;  // 0x005c63c0; 0x00608f2c
            case 0x40: strcpy(AnimationLabels[0x40], "S22"); continue;  // 0x005c63c0; 0x00608f28
            case 0x41: strcpy(AnimationLabels[0x41], "S23"); continue;  // 0x005c63c0; 0x00608f24
            case 0x42: strcpy(AnimationLabels[0x42], "S24"); continue;  // 0x005c63c0; 0x00608f20
            case 0x43: strcpy(AnimationLabels[0x43], "S25"); continue;  // 0x005c63c0; 0x00608f1c
            case 0x44: strcpy(AnimationLabels[0x44], "S26"); continue;  // 0x005c63c0; 0x00608f18
            case 0x45: strcpy(AnimationLabels[0x45], "S27"); continue;  // 0x005c63c0; 0x00608f14
            case 0x46: strcpy(AnimationLabels[0x46], "S28"); continue;  // 0x005c63c0; 0x00608f10
            case 0x4d: strcpy(AnimationLabels[0x4d], "S29"); continue;  // 0x005c63c0; 0x00608f0c
            case 0x27: strcpy(AnimationLabels[0x27], "T01"); continue;  // 0x005c63c0; 0x00608f08
            case 0x28: strcpy(AnimationLabels[0x28], "T02"); continue;  // 0x005c63c0; 0x00608f04
            case 0x29: strcpy(AnimationLabels[0x29], "T03"); continue;  // 0x005c63c0; 0x00608f00
            case 0x2a: strcpy(AnimationLabels[0x2a], "T04"); continue;  // 0x005c63c0; 0x00608efc
            case 0x2b: strcpy(AnimationLabels[0x2b], "T05"); continue;  // 0x005c63c0; 0x00608ef8
            case 0x2c: strcpy(AnimationLabels[0x2c], "T06"); continue;  // 0x005c63c0; 0x00608ef4
            case 0x2d: strcpy(AnimationLabels[0x2d], "T07"); continue;  // 0x005c63c0; 0x00608ef0
            case 0x2e: strcpy(AnimationLabels[0x2e], "T08"); continue;  // 0x005c63c0; 0x00608eec
            case 0x2f: strcpy(AnimationLabels[0x2f], "T09"); continue;  // 0x005c63c0; 0x00608ee8
        }
        if ((unsigned)i > 0x4e) AnimationLabels[i][0] = '\0';
    } while (++i < 0x4f);
}
