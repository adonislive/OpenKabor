#include <stdlib.h>  // rand (the real C runtime header)
extern int g_0x005ff6a0[];
#include "EQMisc.h"
extern "C" {
}

// 0x004530b2 EQ_LoadingS_SetProgressBar2?
#include "EQ_LoadingS.h"
int EQ_LoadingS::SetProgressBar2_()   // 0x004530b2
{
    int val;
    do {
        val = g_0x005ff6a0[rand() % 57];  // 0x005c71c0
    } while (!val);
    return val;
}
