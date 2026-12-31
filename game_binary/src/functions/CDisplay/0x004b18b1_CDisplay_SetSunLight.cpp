extern int g_0x0063b958; // currentSkyHeading

// 0x004b18b1 CDisplay_SetSunLight

#include "CDisplay.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "EQMisc.h"   // g_ZoneInfo
extern "C" int g_0x005e85a8;             // 1/60 const
extern "C" float g_0x00621be8[];           // red index table
extern "C" float g_0x00621c48[];           // green index table
extern "C" float g_0x00621ca8[];           // blue index table
extern "C" float g_0x00621af8[];           // ambient index table

#include "EQGfx_Dx8.h"   // t3dFloatSine, t3dFloatCosine, t3dSetDirectionalLightNormal




// 0x004b18b1
void CDisplay::SetSunLight()
{
    int currentHour;
    int currentMinute;
    float color[3];
    float lightDir[3];

    if (World != 0 && WorldDisplayStarted != 0) {
        unsigned char tt = g_ZoneInfo.TimeType;   // 0x0079892C
        if (tt == 2 || tt == 1 || tt == 5) {
            GetSkyTime(&currentHour, &currentMinute);   // 0x004b1817
            int hour = currentHour + 1;
            if (hour > 0x18) hour = 1;
            currentHour = currentHour - 1;
            hour = hour - 1;
            float fMin = (float)(int)currentMinute;
            float minuteFraction = fMin * *(float*)&g_0x005e85a8;
            color[0] = (g_0x00621be8[hour] - g_0x00621be8[currentHour]) * minuteFraction + g_0x00621be8[currentHour];
            color[1] = (g_0x00621c48[hour] - g_0x00621c48[currentHour]) * minuteFraction + g_0x00621c48[currentHour];
            color[2] = (g_0x00621ca8[hour] - g_0x00621ca8[currentHour]) * minuteFraction + g_0x00621ca8[currentHour];
            _imp__t3dSetLightDefinitionColorIntensityList(SunLightDefinition, color);   // 0x007f9b40
            lightDir[0] = 0.0f;
            lightDir[1] = t3dFloatSine(512.0f - *(float*)&g_0x0063b958);   // 0x007f9998; 0x005e84f8
            lightDir[2] = -t3dFloatCosine(512.0f - *(float*)&g_0x0063b958);   // 0x007f998c; 0x005e84f8
            t3dSetDirectionalLightNormal(SunDirectionalLight, lightDir);   // 0x007f9b28
        } else {
            color[0] = 0.0f;
            color[1] = 0.0f;
            color[2] = 0.0f;
            _imp__t3dSetLightDefinitionColorIntensityList(SunLightDefinition, color);   // 0x007f9b40
        }
        SetAmbientLight(g_0x00621af8[SkyStep]); // 0x004b234b
    }
}
