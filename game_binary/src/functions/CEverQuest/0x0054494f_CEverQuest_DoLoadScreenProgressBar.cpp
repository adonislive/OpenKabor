#include <stdio.h>  // vsprintf (the real C runtime header)

// 0x0054494f CEverQuest::DoLoadScreenProgressBar




#include "CEverQuest.h"
#include "EQ_LoadingS.h"
void CEverQuest::DoLoadScreenProgressBar(int progress, const char* fmt, ...)   // 0x0054494f
{
    if (g_pLoadingS) {
        char buf[2048];
        vsprintf(buf, fmt, (char*)&fmt + 4);  // 0x005ca003
        (g_pLoadingS)->SetProgressBar(progress, buf); // 0x00452ff7
    }
}
