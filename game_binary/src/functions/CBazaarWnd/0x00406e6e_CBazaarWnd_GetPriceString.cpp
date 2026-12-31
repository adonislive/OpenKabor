
// 0x00406e6e CBazaarWnd_GetPriceString
// Twin: 0x0040570e CBazaarSearchWnd_GetPriceString (272B, SOLVED)
// Diff: this fn adds strlen check + strcpy fallback at end

#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen (the real C runtime header)
extern "C" char g_0x0062ffe0[];                        // empty string
extern "C" char g_0x00630160[256];                     // result buffer
extern "C" const char g_0x005fba28[];


#include "CBazaarWnd.h"
char* CBazaarWnd::GetPriceString(unsigned int coinAmount)   // 0x00406e6e
{
    char platBuf[16], goldBuf[16], silverBuf[16], copperBuf[16];

    unsigned int plat = coinAmount / 1000;
    unsigned int gold = (coinAmount % 1000) / 100;
    unsigned int silver = (coinAmount % 100) / 10;
    unsigned int copper = coinAmount % 10;

    if ((int)plat > 0) {
        sprintf(platBuf, " %dp", plat);  // 0x005c5f6c; 0x005fba5c
    } else {
        strcpy(platBuf, g_0x0062ffe0);  // 0x005c63c0
    }
    if ((int)gold > 0) {
        sprintf(goldBuf, " %dg", gold);  // 0x005c5f6c; 0x005fba54
    } else {
        strcpy(goldBuf, g_0x0062ffe0);  // 0x005c63c0
    }
    if ((int)silver > 0) {
        sprintf(silverBuf, " %ds", silver);  // 0x005c5f6c; 0x005fba4c
    } else {
        strcpy(silverBuf, g_0x0062ffe0);  // 0x005c63c0
    }
    if ((int)copper > 0) {
        sprintf(copperBuf, " %dc", copper);  // 0x005c5f6c; 0x005fba44
    } else {
        strcpy(copperBuf, g_0x0062ffe0);  // 0x005c63c0
    }

    sprintf(g_0x00630160, "%s%s%s%s", platBuf, goldBuf, silverBuf, copperBuf);  // 0x005c5f6c; 0x005fba38
    if (strlen(g_0x00630160) == 0) {  // 0x005c69d0
        strcpy(g_0x00630160, g_0x005fba28);  // 0x005c63c0
    }
    return g_0x00630160;
}
