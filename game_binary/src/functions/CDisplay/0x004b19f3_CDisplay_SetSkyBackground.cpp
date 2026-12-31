extern int g_0x006028cc; // best guess: null_00000001h_006028cc
extern int g_0x0063b948; // best guess: currentSkyTextureId
extern int g_0x0063b94c; // best guess: skyIntensity
extern int g_0x0063b958; // best guess: currentSkyHeading
extern int g_0x0063b95c; // best guess: secondarySkyHeading
extern int g_0x0063be8c; // best guess: null_00000000h_0063be8c
extern int g_0x0063d6fc; // best guess: startSkyRotation
extern int g_0x0063d700; // best guess: skyRotationRange
extern int g_0x0063d704; // best guess: null_00000000h_0063d704
extern int g_0x0063d708; // best guess: null_00000000h_0063d708
extern int g_0x0063d710; // best guess: null_00000000h_0063d710
extern int g_0x0063d714; // best guess: null_00000000h_0063d714

#include "CDisplay.h"
#include "EQMisc.h"   // EqGetTime 0x004f35e0




// 0x004b19f3
void CDisplay::SetSkyBackground()
{
    int targetSkyTextureIndex;
    unsigned int elapsedTransitionTime;
    int transitionDuration;
    int skyIndex;
    int transitionTimeOffset = 0;
    int gameTime[2];
    int rotIndex;

    GameTimeMs = ((unsigned int)EqGetTime());
    GetSkyTime(&gameTime[0], &gameTime[1]);   // 0x004b1817
    unsigned int gameHours = gameTime[0], gameMinutes = gameTime[1];
    int skyTextureIndex = (int)(gameHours * 0x3c + gameMinutes) / 0xc;
    int rem1440 = (int)((gameHours + 0x15) * 0x3c + gameMinutes) % 0x5a0;
    if (skyTextureIndex >= 0xf) {
        if (skyTextureIndex < 0x2d) {
            targetSkyTextureIndex = 0xe;
            skyIndex = (skyTextureIndex + 0x1d) % 0x3c;
            transitionDuration = 0x24;
            transitionTimeOffset = 0;
        }
        else {
            if (skyTextureIndex < 0x4b) {
                targetSkyTextureIndex = 0xe;
                skyIndex = targetSkyTextureIndex;
                transitionDuration = 0;
                transitionTimeOffset = (0x168 - rem1440 % 0x168) * 3;
                goto LAB_setc4;
            }
            if (skyTextureIndex >= 0x69) { targetSkyTextureIndex = 0x2c; skyIndex = targetSkyTextureIndex; transitionDuration = 0; transitionTimeOffset = (0x168 - rem1440 % 0x168) * 3; goto LAB_setc4; }
            skyIndex = skyTextureIndex - 0x3d;
            targetSkyTextureIndex = 0x2c;
            transitionDuration = 0x24;
            transitionTimeOffset = 0;
        }
    }
    else {
LAB_a7f:
        targetSkyTextureIndex = 0x2c;
        skyIndex = targetSkyTextureIndex;
        transitionDuration = 0;
        transitionTimeOffset = (0x168 - rem1440 % 0x168) * 3;
    }
LAB_setc4:
    SkyStep = (unsigned char)skyIndex;
    if (0x3b < (unsigned char)skyIndex) {
        SkyStep = 0;
    }
    if (skyIndex == 0xe) {
        if (targetSkyTextureIndex != 0xe) goto LAB_b40;
        *(float*)&g_0x0063d700 = 128.0f;
        *(float*)&g_0x0063d6fc = 448.0f;
        g_0x0063d704 = (transitionTimeOffset + -0x438) * 1000 + GameTimeMs;
        g_0x0063d708 = 0x107ac0;
        g_0x006028cc = 1;
    }
    else {
        if ((skyIndex != 0x2c) || (targetSkyTextureIndex != 0x2c)) {
            if (targetSkyTextureIndex == 0xe) {
                rotIndex = 0xe - skyIndex;
                if (rotIndex < 0) {
                    rotIndex += 0x3c;
                }
                *(float*)&g_0x0063d700 = 128.0f;
                *(float*)&g_0x0063d6fc = 320.0f;
                goto LAB_b5e;
            }
            goto LAB_b40;
        }
        *(float*)&g_0x0063d700 = 128.0f;
        *(float*)&g_0x0063d6fc = 192.0f;
        g_0x0063d704 = (transitionTimeOffset + -0x438) * 1000 + GameTimeMs;
        g_0x0063d708 = 0x107ac0;
        g_0x006028cc = 1;
    }
    goto LAB_b93;
LAB_b40:
    if (targetSkyTextureIndex != 0x2c) goto LAB_b93;
    rotIndex = 0x2c - skyIndex;
    *(float*)&g_0x0063d700 = 128.0f;
    *(float*)&g_0x0063d6fc = 64.0f;
LAB_b5e:
    g_0x0063d704 = (rotIndex * transitionDuration + -0x438 + transitionTimeOffset) * 1000 + GameTimeMs;
    g_0x0063d708 = 0x107ac0;
    g_0x006028cc = rotIndex;
LAB_b93:
    {
        elapsedTransitionTime = GameTimeMs - (unsigned int)g_0x0063d704;
        float headingAngle = (float)elapsedTransitionTime * *(float*)&g_0x0063d700 / (float)g_0x0063d708 + *(float*)&g_0x0063d6fc;
        *(float*)&g_0x0063b958 = headingAngle;
        headingAngle = FixHeading(headingAngle);
        *(float*)&g_0x0063b958 = headingAngle;
        float secondary = headingAngle + 256.0f;   // 0x005e84dc
        *(float*)&g_0x0063b95c = secondary;
        secondary = FixHeading(secondary);
        *(float*)&g_0x0063b95c = secondary;
    }
    g_0x0063b948 = (int)(unsigned int)SkyStep;
    *(float*)&g_0x0063b94c = 1.0f;
    g_0x0063be8c = GameTimeMs;
    g_0x0063d710 = transitionDuration * 1000;
    if (transitionTimeOffset != 0) {
        g_0x0063d714 = transitionTimeOffset * 1000 + GameTimeMs;
    } else {
        g_0x0063d714 = g_0x0063d710 + GameTimeMs;
    }
    SetSunLight();   // 0x004b18b1 (the class's own member)
}
