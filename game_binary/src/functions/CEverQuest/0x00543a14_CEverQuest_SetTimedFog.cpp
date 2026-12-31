#include "CDisplay.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "EQMisc.h"   // g_ZoneInfo
// 0x00543a14 CEverQuest_SetTimedFog
extern "C" unsigned char g_0x0063b7c8;   // fog mode (FogRelatedSkyRelated)


#include "CEverQuest.h"
void CEverQuest::SetTimedFog(int p1)   // 0x00543a14
{
    short red, green, blue;

    if (g_0x0063b7c8 == 5) {
        red = FogRed;
        green = FogGreen;
        blue = FogBlue;
        if (red < 1) red = 1;
        if (red > 0xfe) red = 0xfe;
        if (green < 1) green = 1;
        if (green > 0xfe) green = 0xfe;
        if (blue < 1) blue = 1;
        if (blue > 0xfe) blue = 0xfe;
        g_pDisplay->SetFog(1, 0.0f, 100.0f, red, green, blue); // 0x004add26
        return;
    } else if (g_0x0063b7c8 == 6) {
        red = FogRed;
        green = FogGreen;
        blue = FogBlue;
        if (red < 1) red = 1;
        if (red > 0xfe) red = 0xfe;
        if (green < 1) green = 1;
        if (green > 0xfe) green = 0xfe;
        if (blue < 1) blue = 1;
        if (blue > 0xfe) blue = 0xfe;
        g_pDisplay->SetFog(1, 0.0f, 50.0f, red, green, blue); // 0x004add26
        return;
    } else if (g_0x0063b7c8 == 7) {
        red = FogRed;
        green = FogGreen;
        blue = FogBlue;
        if (red < 1) red = 1;
        if (red > 0xfe) red = 0xfe;
        if (green < 1) green = 1;
        if (green > 0xfe) green = 0xfe;
        if (blue < 1) blue = 1;
        if (blue > 0xfe) blue = 0xfe;
        g_pDisplay->SetFog(1, 0.0f, 50.0f, red, green, blue); // 0x004add26
        return;
    } else if (g_0x0063b7c8 == 8) {
        red = FogRed;
        green = FogGreen;
        blue = FogBlue;
        if (red < 1) red = 1;
        if (red > 0xfe) red = 0xfe;
        if (green < 1) green = 1;
        if (green > 0xfe) green = 0xfe;
        if (blue < 1) blue = 1;
        if (blue > 0xfe) blue = 0xfe;
        g_pDisplay->SetFog(1, 0.0f, 50.0f, red, green, blue); // 0x004add26
        return;
    } else if (g_0x0063b7c8 == 9) {
        red = FogRed;
        green = FogGreen;
        blue = FogBlue;
        if (red < 1) red = 1;
        if (red > 0xfe) red = 0xfe;
        if (green < 1) green = 1;
        if (green > 0xfe) green = 0xfe;
        if (blue < 1) blue = 1;
        if (blue > 0xfe) blue = 0xfe;
        g_pDisplay->SetFog(1, 90.0f, 100.0f, red, green, blue); // 0x004add26
        return;
    } else if (g_0x0063b7c8 == 10) {
        red = FogRed;
        green = FogGreen;
        blue = FogBlue;
        if (red < 1) red = 1;
        if (red > 0xfe) red = 0xfe;
        if (green < 1) green = 1;
        if (green > 0xfe) green = 0xfe;
        if (blue < 1) blue = 1;
        if (blue > 0xfe) blue = 0xfe;
        g_pDisplay->SetFog(1, 0.0f, 400.0f, red, green, blue); // 0x004add26
        return;
    } else {
        unsigned short redU, greenU, blueU;
        float minFog;
        float fogEnd;
        if (g_ZoneInfo.TimeType == 2 || g_ZoneInfo.TimeType == 1 || g_ZoneInfo.TimeType == 5) {   // 0x0079892C
            redU = FogRed;
            greenU = FogGreen;
            blueU = FogBlue;
            if (g_pDisplay->WeatherActive != 0) {
                minFog = g_pDisplay->FogStart;
                fogEnd = g_pDisplay->FogEnd;
            } else {
                minFog = g_ZoneInfo.fogBaseStart[0];   // 0x00798908
                fogEnd = g_ZoneInfo.fogBaseEnd[0];   // 0x00798918
            }
            if (minFog < 30.0f) minFog = 30.0f;
            if (fogEnd < 105.0f) fogEnd = 105.0f;
        } else {
            redU = g_ZoneInfo.FogColorRed[0];   // 0x007988FB
            greenU = g_ZoneInfo.FogColorGreen[0];   // 0x007988ff
            blueU = g_ZoneInfo.FogColorBlue[0];   // 0x00798903
            minFog = g_ZoneInfo.fogBaseStart[0];   // 0x00798908
            fogEnd = g_ZoneInfo.fogBaseEnd[0];   // 0x00798918
        }
        if ((short)redU < 1) redU = 1;
        if ((short)redU > 0xfe) redU = 0xfe;
        if ((short)greenU < 1) greenU = 1;
        if ((short)greenU > 0xfe) greenU = 0xfe;
        if ((short)blueU < 1) blueU = 1;
        if ((short)blueU > 0xfe) blueU = 0xfe;
        g_pDisplay->SetFog(1, minFog, fogEnd, redU, greenU, blueU); // 0x004add26
        return;
    }
}
