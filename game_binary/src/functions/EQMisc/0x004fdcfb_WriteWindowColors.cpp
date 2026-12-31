
// 0x004fdcfb WriteWindowColors
// Mac __Z17WriteWindowColorsPciiii, PPC WriteWindowColors__FPciiii; the old label and file name were WriteWindowColor.
// __cdecl(char* window_name, int red, int green, int blue, int trans) -> int (returns 1)
// Calls: strcpy x4, _strcat x4, EQ_Overlay_WritePrivateProfileWindowValue x4
// Each iter loads g_0x007f9574 into ECX (dead load, 6B each, 4 iters = 24B)

#include <string.h>  // strcpy, strcat (the real C runtime header)

#include "EQ_Overlay.h"
#include "EQ_Main.h"
extern char strings_Bmaster1Bmp[];   // 0x00600f9c (the block; uses below at offsets into it)
extern "C" char strings_WinTrans[];   // 0x0060cdec

extern "C" int __cdecl WriteWindowColors(char* window_name, int red, int green, int blue, int trans)   // 0x004fdcfb
{
    char buf[128];

    strcpy(buf, window_name);  // 0x005c63c0
    strcat(buf, strings_WinTrans + 32);  // 0x005c63d0; 0x0060ce0c
    g_pEQMain->WritePrivateProfileWindowValue(strings_Bmaster1Bmp + 832, buf, red); // 0x0046a5ac; 0x006012dc

    strcpy(buf, window_name);  // 0x005c63c0
    strcat(buf, strings_WinTrans + 20);  // 0x005c63d0; 0x0060ce00
    g_pEQMain->WritePrivateProfileWindowValue(strings_Bmaster1Bmp + 832, buf, green); // 0x0046a5ac; 0x006012dc

    strcpy(buf, window_name);  // 0x005c63c0
    strcat(buf, strings_WinTrans + 12);  // 0x005c63d0; 0x0060cdf8
    g_pEQMain->WritePrivateProfileWindowValue(strings_Bmaster1Bmp + 832, buf, blue); // 0x0046a5ac; 0x006012dc

    strcpy(buf, window_name);  // 0x005c63c0
    strcat(buf, strings_WinTrans);  // 0x005c63d0; 0x0060cdec
    g_pEQMain->WritePrivateProfileWindowValue(strings_Bmaster1Bmp + 832, buf, trans); // 0x0046a5ac; 0x006012dc

    return 1;
}
