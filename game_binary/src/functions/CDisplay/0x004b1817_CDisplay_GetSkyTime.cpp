#include "EQMisc.h"   // StartWorldDisplayZoneIndex
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
extern int g_0x007b9648; // best guess: EQ_ZONE_ID

// 0x004b1817 CDisplay_GetSkyTime
// MMOBUGS's list (EQClasses.cpp:3649, GetSkyTime(int*, int*), between SetSkyLayer 0x004b17fa and SetSunLight 0x004b18b1, as
// here) and PPC (GetSkyTime__8CDisplayFPiPi) name it; ours was GetGameTimeInfo. It gives the sky's hour and minute: the zone's
// sky_lock hour if set, the world's time for zone time types 1, 2 and 5, and a fixed hour in four zones.

#include "CDisplay.h"
#include "EQWorldData.h"



// 0x004b1817
int CDisplay::GetSkyTime(int* hourPtr, int* minutePtr)
{
    int hourOverride = g_ZoneInfo.sky_lock;   // 0x007989A0
    int ret = 0;
    if (hourOverride <= ret || hourOverride >= 25) goto check_time;
    *hourPtr = hourOverride;
    *minutePtr = ret;
    ret = 1;
    goto done;
check_time:
    {
        char timeType = g_ZoneInfo.TimeType;   // 0x0079892C
        if (timeType == 2 || timeType == 1 || timeType == 5) goto read_world;
        *hourPtr = ret;
        *minutePtr = ret;
        goto zone_check;
    read_world:
        *hourPtr = g_pEQWorldData->Hour;
        *minutePtr = g_pEQWorldData->Minute;
    }
zone_check:
    switch (StartWorldDisplayZoneIndex) {   // 0x007b9648
        case 0x3f:
        case 0x4c:
            *hourPtr = 6;
            break;
        case 0x47:
            *hourPtr = 18;
            break;
        case 0x7b:
            *hourPtr = 10;
            break;
        default:
            goto done;
    }
    *minutePtr = ret;
    ret = 1;
done:
    return ret;
}
