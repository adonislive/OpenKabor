#include "EqSoundManager.h"
#include "CDisplay.h"
// 0x004ac00d CDisplay_StopWeather

// 0x004ac00d
void CDisplay::StopWeather(short wType, unsigned char immediate) {   // short, unsigned char: Mac, PPC; was char, char
    WeatherType = wType;
    short cur = WeatherFade;
    WeatherChanging = 1;
    WeatherStarting = 0;
    if (cur <= (short)0xffff || cur == 0x100) {
        WeatherFade = 0;
    } else {
        WeatherFade = (short)(0x100 - cur);
    }
    if (immediate == 0) {
        g_pEqSoundManager->EmitterSetRaining(0); // 0x004d61c8
        g_pEqSoundManager->EmitterSetWind(0); // 0x004d61e0
        WeatherFade = 0x100;
        ProcessWeather();   // 0x004abfda
    }
}
