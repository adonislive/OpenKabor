// 0x004abfda CDisplay_ProcessWeather
// MMOBUGS's list (EQClasses.cpp:3541, right after StartWeather 0x004abf73, as here) names it; Mac's and PPC's strings have
// no name for it. Ours was StartWeather2, but it starts nothing: it sets the ambient light for the sky step, then runs
// ProcessCloud 0x004ac5d5 while the weather changes, otherwise LightningStrike 0x004ac087.
#include "CDisplay.h"
extern "C" float g_0x00621af8[];

// 0x004abfda
void CDisplay::ProcessWeather() {
    SetAmbientLight(g_0x00621af8[SkyStep]);
    if (WeatherChanging) {
        ProcessCloud();
    } else {
        LightningStrike();
    }
}
