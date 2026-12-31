
// 0x0040570e CBazaarSearchWnd_GetPriceString

#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern "C" char g_0x0062ffe0[];
extern "C" char g_0x0063011c[256];


#include "CBazaarSearchWnd.h"
char* CBazaarSearchWnd::GetPriceString(unsigned int price)   // 0x0040570e
{
    char platBuf[16], goldBuf[16], silverBuf[16], copperBuf[16];

    unsigned int plat = price / 1000;
    unsigned int gold = (price % 1000) / 100;
    unsigned int silver = (price % 100) / 10;
    unsigned int copper = price % 10;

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

    sprintf(g_0x0063011c, "%s%s%s%s", platBuf, goldBuf, silverBuf, copperBuf);  // 0x005c5f6c; 0x005fba38
    return g_0x0063011c;
}
