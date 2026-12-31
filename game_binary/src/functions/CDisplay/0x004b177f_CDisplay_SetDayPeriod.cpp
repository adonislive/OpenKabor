
// 0x004b177f CDisplay_SetDayPeriod
#include <time.h>  // time (the real C runtime header)
#include "CDisplay.h"
#include "EQWorldData.h"
#include "EQMisc.h"   // EqGetTime 0x004f35e0

// 0x004b177f
void CDisplay::SetDayPeriod(char hour) {   // the argument is an hour (callers pass 0x10, 0x17, 0x18)
    g_pEQWorldData->Hour = hour;
    g_pEQWorldData->Minute = 0;
    int gt = EqGetTime();
    g_pEQWorldData->LastUpdateTime = gt;
    int rt = time(0);  // 0x005c664d
    g_pEQWorldData->BaseTime = rt;
    g_pEQWorldData->BaseHour = g_pEQWorldData->Hour;
    g_pEQWorldData->BaseMinute = g_pEQWorldData->Minute;
    g_pEQWorldData->BaseDay = g_pEQWorldData->Day;
    g_pEQWorldData->BaseMonth = g_pEQWorldData->Month;
    g_pEQWorldData->BaseYear = g_pEQWorldData->Year;
    SetSkyBackground();
}
