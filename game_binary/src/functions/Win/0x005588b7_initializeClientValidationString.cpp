extern "C" unsigned char g_0x00807e70[];   // container of the data around 0x00807e70
extern "C" unsigned char g_0x00807e4c[];   // container of the data around 0x00807e4c
#include "EQMisc.h"

// 0x005588b7 initializeClientValidationString
extern "C" volatile char g_0x00808e90;   // 0x00808e91, 0x00808e92, 0x00808e93
extern "C" volatile char g_0x00808e94;   // 0x00808e96, 0x00808e97, 0x00808e95
extern "C" volatile char g_0x00808e98;   // 0x00808e99
void __cdecl initializeClientValidationString() {   // 0x005588b7
    // Left on purpose, stores kept in their guarded form: 0x00808e90 .. 0x00808e99 is one char string ("4@60<4P4G4"), the
    // validation string PreInitEverQuest reads with strlen and decodes ('P' -> '.', the rest + 0x11), spread over the three
    // containers g_0x00808e90 / 94 / 98; 0x00807e69 and 0x00807e8d are byte 29 of the two 32-byte character tables
    // (g_0x00807e4c, g_0x00807e70) that PreInitEverQuest fills.
    (*(volatile char*)((unsigned char*)&g_0x00807e4c + 0x1d)) = 0x50; (*(volatile char*)((unsigned char*)&g_0x00807e70 + 0x1d)) = 0x2e;   // 0x00807e69
    g_0x00808e90 = 0x34; (*(volatile char*)((unsigned char*)&g_0x00808e90 + 0x1)) = 0x40; (*(volatile char*)((unsigned char*)&g_0x00808e90 + 0x2)) = 0x36; (*(volatile char*)((unsigned char*)&g_0x00808e90 + 0x3)) = 0x30;   // 0x00808e91, 0x00808e92, 0x00808e93
    g_0x00808e94 = 0x3c; (*(volatile char*)((unsigned char*)&g_0x00808e94 + 0x1)) = 0x34; (*(volatile char*)((unsigned char*)&g_0x00808e94 + 0x2)) = 0x50; (*(volatile char*)((unsigned char*)&g_0x00808e94 + 0x3)) = 0x34;   // 0x00808e96, 0x00808e97, 0x00808e95
    g_0x00808e98 = 0x47; (*(volatile char*)((unsigned char*)&g_0x00808e98 + 0x1)) = 0x34;   // 0x00808e99
}
