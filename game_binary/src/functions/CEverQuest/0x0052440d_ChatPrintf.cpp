extern "C" unsigned char g_0x007f95c0[];   // container of the data around 0x007f95c0
#include <stdio.h>  // sprintf, vsprintf (the real C runtime header)
#include "EQMisc.h"   // g_PrintfCounter

// 0x0052440d ChatPrintf
// Ours; PPC's printf_eq__FPCce, in this function's slot, says less of where it prints (a note). The old label and file name were
// printf.

#include "CEverQuest.h"

int __cdecl ChatPrintf(const char* fmt, ...)   // 0x0052440d
{
    char buf1[2048];
    char buf2[2048];

    vsprintf(buf1, fmt, (char*)&fmt + 4);  // 0x005ca003

    unsigned int counter = g_PrintfCounter;   // 0x007f95c2
    g_PrintfCounter++;   // 0x007f95c2

    sprintf(buf2, "%05u:%s", counter, buf1);  // 0x005c5f6c; 0x00611e78

    if (g_pEverQuest != 0) {
        g_pEverQuest->dsp_chat(buf2); // 0x005380fd
    }
    return 0;
}
