// 0x004abf73 CDisplay_StartWeather
#include "CDisplay.h"
// 0x004abf73
void CDisplay::StartWeather(short wt, unsigned char wf) {
    WeatherType = (char)wt;
    int t = GameTimeMs;
    WeatherActive = 1;
    WeatherChanging = 1;
    WeatherStarting = 1;
    WeatherFade = 0;
    FogStartStep = 0.0f;
    NextWeatherFadeTime = t;
    FogEndStep = 0.0f;
    NextLightningTime = t;
    LightningIntensity = 0;
    if (!wf) {
        WeatherFade = 0x100;
        ProcessWeather();   // 0x004abfda (was g_0x004abfda())
    }
}
