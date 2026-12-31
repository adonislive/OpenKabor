#include "EqSoundManager.h"
#include <stdlib.h>  // rand (the real C runtime header)
extern int g_0x006028c4; // best guess: null_0000008Fh_006028c4

// 0x004ac087 CDisplay_LightningStrike
#include "CDisplay.h"
#include "EQMisc.h"

// 0x004ac087
void CDisplay::LightningStrike()
{
    if (GameTimeMs < NextLightningTime) return;
    char wType = WeatherType;
    if (wType == 1) {
        char intensity = LightningIntensity;
        if (intensity) {
            g_0x006028c4 = (intensity == (char)0x8f) + 0x8f;
        } else {
            int r = RandNbr();
            int rem = r % 100;
            rem++;
            g_0x006028c4 = (rem >= 50) + 0x8f;
        }
        g_pEqSoundManager->WavePlay(g_0x006028c4, 0); // 0x004d518b
        LightningFlash = 1;
    } else if (wType == 2) {
        g_pEqSoundManager->EmitterSetWind(1); // 0x004d61e0
    }
    if (!LightningIntensity) {
        int r = rand();  // 0x005c71c0
        LightningIntensity = (r % 100 < 30) ? (char)g_0x006028c4 : (char)0;
    } else {
        LightningIntensity = 0;
    }
    int delay;
    if (!LightningIntensity) {
        int r = rand();  // 0x005c71c0
        delay = r % 10000;
        if (delay < 10000) delay += 10000;
    } else {
        int r = rand();  // 0x005c71c0
        delay = r % 1000;
    }
    NextLightningTime = GameTimeMs + delay;
}
