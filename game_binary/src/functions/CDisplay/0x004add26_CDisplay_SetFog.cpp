#include "EQMisc.h"   // g_Sky
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
extern int g_0x00798ae0; // DrawTheSky_SkyLayers
// 0x004add26 CDisplay_SetFog
// __thiscall, RET 0x18 (6 stack args)
// 19 branches, float math

#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dSetFog
extern "C" {
#pragma bss_seg(".datz$0063b7c8")
extern "C" { char g_0x0063b7c8; }   // 0x0063b7c8 zero-fill: placed by its section name
#pragma bss_seg()
    extern float g_0x00799660;       // _FogBool__ (defined in CDisplay_data.cpp)
#pragma bss_seg(".datz$00798984")
extern "C" { float g_0x00798984; }   // 0x00798984 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798980")
extern "C" { float g_0x00798980; }   // 0x00798980 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f9b30")
    void (* g_0x007f9b30)(int, float, float, unsigned char, unsigned char, unsigned char);   // t3dSetFog: this file's placement definition of the pointer
#pragma bss_seg()
}




// 0x004add26
void CDisplay::SetFog(int fogEnabled, float fogStart, float fogEnd, unsigned char red, unsigned char green, unsigned char blue)
{
    int shouldAdjustFog = 1;

    if (FogAvailable == 0)
        return;

    char skyRel = g_0x0063b7c8;
    if (skyRel == 5 || skyRel == 6 || skyRel == 7 ||
        skyRel == 9 || skyRel == 10 || skyRel == 8) {
        shouldAdjustFog = 0;
    }

    float *pFogEnd = &fogEnd;

    float e;
    if (fogStart < 0.1f) {
        e = *pFogEnd;
        if (e < 0.1f) {
            fogStart = YonClip - 50.0f;
            e        = YonClip - 1.0f;
        }
    } else {
        e = fogEnd;
    }

    if (fogStart < 0.0f)
        fogStart = 0.0f;

    if (e < fogStart)
        e = fogStart + 50.0f;

    if (red == 0 && green == 0 && blue == 0) {
        red   = 0xC0;
        green = 0xC0;
        blue  = 0xC0;
    }

    if (g_Sky == 0) {   // 0x00798ae0
        SkyMode = 0;
    } else {
        SkyMode = g_ZoneInfo.SkyType;   // 0x0079895E
    }

    if (fogEnabled != 0) {
        if (g_0x00799660 != 1.0f && shouldAdjustFog == 1 && WeatherActive == 0) {
            fogStart = e - fogStart;
            if (g_0x00799660 > 1.0f) {
                float k1 = (g_ZoneInfo.MaxClip - g_ZoneInfo.fogBaseEnd[0]) * 0.33333334f;   // 0x00798984, 0x00798918
                e = g_ZoneInfo.fogBaseEnd[0] + k1 * (g_0x00799660 - 1.0f);   // 0x00798918
            } else {
                e = g_ZoneInfo.MinClip + (g_ZoneInfo.fogBaseEnd[0] - g_ZoneInfo.MinClip) * (g_0x00799660 - 0.1f);   // 0x00798980, 0x00798918
            }
            fogStart = e - fogStart;
            if (fogStart < 0.0f)
                fogStart = 0.0f;
        }
        FogEnabled = fogEnabled;
        if (shouldAdjustFog && fogEnabled == 1) {
            FogEnd = e;
            FogStart = fogStart;
        }
        FogRed = red;
        FogGreen = green;
        FogBlue = blue;
        if (e < 101.0f)
            SkyMode = 0;
        fogEnd = e;
    } else {
        fogEnd = 600.0f;
    }

    if (YonClip != fogEnd)
        SetYon(fogEnd); // 0x004aca7f

    t3dSetFog(fogEnabled, fogStart, fogEnd, red, green, blue);   // 0x007f9b30
}
