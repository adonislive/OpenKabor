#include "EQ_CharSelS.h"
#include "EQPlayer.h"
#include "CDisplay.h"

// 0x004abc45 CDisplay::SetLoadZoneWeather
extern "C" int g_0x005e76dc;
// 0x004abc45
void CDisplay::SetLoadZoneWeather()
{
    SetDayPeriod(0x18);
    SetSunLight();
    g_pDisplay->SetYon(*(float*)&g_0x005e76dc);
}
