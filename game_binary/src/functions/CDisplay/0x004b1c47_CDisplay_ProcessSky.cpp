extern const float g_0x005e85ac;   // .rdata 0.0025f (was extern int read as *(float*)&g)
extern const float g_0x005e85b0;   // .rdata 0.00025f (was extern int read as *(float*)&g)
extern const float g_0x005e85b4;   // 0x005e85b4 .rdata 0.00069444446f (const: the binary holds it in .rdata; defined in CDisplay_data.cpp)
extern const float g_0x005e85b8;   // .rdata 0.00033333333f (was extern int read as *(float*)&g)
extern int g_0x006028cc; // best guess: null_00000001h_006028cc
extern int g_0x0063b948; // best guess: currentSkyTextureId
extern int g_0x0063b94c; // best guess: skyIntensity
extern int g_0x0063b950;
extern int g_0x0063b954;
extern int g_0x0063b958; // best guess: currentSkyHeading
extern int g_0x0063b95c; // best guess: secondarySkyHeading
extern int g_0x0063b998;
extern int g_0x0063be8c; // best guess: null_00000000h_0063be8c
extern int g_0x0063d6fc; // best guess: startSkyRotation
extern int g_0x0063d700; // best guess: skyRotationRange
extern int g_0x0063d704; // best guess: null_00000000h_0063d704
extern int g_0x0063d708; // best guess: null_00000000h_0063d708
extern int g_0x0063d710; // best guess: null_00000000h_0063d710
extern int g_0x0063d714; // best guess: null_00000000h_0063d714
extern int g_0x0063d718;
extern int g_0x0063d71c; // best guess: null_00000000h_0063d71c
extern int g_0x0063d720; // best guess: null_00000000h_0063d720

// 0x004b1c47 CDisplay_ProcessSky

#include "CDisplay.h"
#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" int g_0x00621af8[];   // sky table


// 0x004b1c47
void CDisplay::ProcessSky()
{
    int hours, minutes;
    int result = GetSkyTime(&hours, &minutes);   // 0x004b1817
    if (result != 0) {
        SetAmbientLight(*(float*)&g_0x00621af8[SkyStep]);
        return;
    }

    unsigned int time = ((unsigned int)EqGetTime());
    unsigned int timeElapsed;
    if ((unsigned int)g_0x0063d71c == hours && (unsigned int)g_0x0063d720 == minutes) {
        timeElapsed = time - (unsigned int)g_0x0063d718;
    } else {
        g_0x0063d718 = (int)time;
        g_0x0063d71c = (int)hours;
        g_0x0063d720 = (int)minutes;
        timeElapsed = 0;
    }

    *(float*)&g_0x0063b998 = ((float)(int)hours * 60.0f + (float)timeElapsed * g_0x005e85b8 + (int)minutes) * g_0x005e85b4;   // 0x005e7810

    if (g_0x0063d708 != 0) {
        unsigned int diff = GameTimeMs - (unsigned int)g_0x0063d704;
        float heading = (float)diff * *(float*)&g_0x0063d700 / (float)g_0x0063d708 + *(float*)&g_0x0063d6fc;
        *(float*)&g_0x0063b958 = heading;
        heading = FixHeading(heading);
        *(float*)&g_0x0063b958 = heading;
        float secondary = heading + 256.0f;   // 0x005e84dc
        *(float*)&g_0x0063b95c = secondary;
        secondary = FixHeading(secondary);
        *(float*)&g_0x0063b95c = secondary;
    }

    *(float*)&g_0x0063b950 = g_0x005e85b0 + *(float*)&g_0x0063b950;
    if (*(float*)&g_0x0063b950 >= 1.0f)   // 0x005e780c
        *(float*)&g_0x0063b950 = 0.0f;

    *(float*)&g_0x0063b954 = g_0x005e85ac + *(float*)&g_0x0063b954;
    if (*(float*)&g_0x0063b954 >= 1.0f)   // 0x005e780c
        *(float*)&g_0x0063b954 = 0.0f;

    unsigned int tick = GameTimeMs;
    if (tick < (unsigned int)g_0x0063d714) {
        unsigned int startTick = (unsigned int)g_0x0063be8c;
        unsigned int elapsed = tick - startTick;
        unsigned int total = (unsigned int)g_0x0063d714 - startTick;
        float ratio = (float)elapsed / (float)total;
        *(float*)&g_0x0063b94c = 1.0f - ratio;   // 0x005e780c
        unsigned int curIdx = SkyStep;
        float skyIntensity = *(float*)&g_0x0063b94c;
        int nextIdx = ((int)curIdx + 1) % 60;
        SetAmbientLight(skyIntensity * *(float*)&g_0x00621af8[curIdx] + (1.0f - skyIntensity) * *(float*)&g_0x00621af8[nextIdx]);
    } else {
        g_0x0063d714 = (int)(GameTimeMs + (unsigned int)g_0x0063d710);
        SkyStep++;
        if (SkyStep > 0x3b)
            SkyStep = 0;
        if (g_0x006028cc-- != 0) {
            *(float*)&g_0x0063b94c = 1.0f;
            g_0x0063b948 = (int)(unsigned int)SkyStep;
            g_0x0063be8c = GameTimeMs;
            SetSunLight();
        } else {
            SetSkyBackground();
        }
    }
}
