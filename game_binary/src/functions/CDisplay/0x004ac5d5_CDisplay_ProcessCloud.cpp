#include "EqSoundManager.h"
#include "EQ_PC.h"
// 0x004ac5d5 CDisplay_ProcessCloud
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dStopPCloudAndAutoDestroy, t3dSetRainColor, t3dCreateParticleCloud
extern "C" int g_0x00799660;   // float _FogBool__

typedef int  (__cdecl *t_cloud)(int, int, float*, int, int);

#include "StringTable.h"

#include "CEverQuest.h"



// 0x004ac5d5
void CDisplay::ProcessCloud()
{
    float particlePosition[3];
    int cloudDensity;
    int cloudDensityStep;
    t_cloud cloudFn;

    particlePosition[0] = 0.0f;
    particlePosition[1] = 0.0f;
    particlePosition[2] = 0.0f;

    if (this->WeatherFade >= 0x100) {
        if (this->WeatherStarting == 0) {
            this->WeatherCloudsOn = 0;
            this->WeatherActive = 0;
            if (this->WeatherType == 1) {
                t3dStopPCloudAndAutoDestroy(this->World, this->RainCloud);   // 0x007f9bb4
                this->RainActive = 0;
                g_pEqSoundManager->EmitterSetRaining(0); // 0x004d61c8
            } else if (this->WeatherType == 2) {
                t3dStopPCloudAndAutoDestroy(this->World, this->SnowCloud);   // 0x007f9bb4
                this->SnowActive = 0;
                g_pEqSoundManager->EmitterSetWind(0); // 0x004d61e0
            }
        } else {
            this->WeatherCloudsOn = 1;
            if (this->WeatherType == 1) {
                if (g_pCharInfo == 0 || g_pCharInfo->ZoneId != 0x48) {
                    g_pEverQuest->dsp_chat( (char*)(// 0x005380fd
                        (int)g_pStringTable->getString((unsigned long)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(STR_IT_BEGINS_TO_RAIN)))))))))))), 0))); // 0x007f9490; 0x00550efe
                    t3dSetRainColor(0);   // 0x007f9b88
                } else {
                    g_pEverQuest->dsp_chat( (char*)(// 0x005380fd
                        (int)g_pStringTable->getString(STR_IT_BEGINS_TO_RAIN_BLOOD, 0))); // 0x007f9490; 0x00550efe
                    t3dSetRainColor(1);   // 0x007f9b88
                }
                this->RainSCloud = t3dCreateParticleCloud(g_pDisplay->World, this->RainSCloudDefinition, particlePosition, 0, 0);   // 0x007f98cc
                this->RainWCloud = t3dCreateParticleCloud(g_pDisplay->World, this->RainWCloudDefinition, particlePosition, 0, 0);   // 0x007f98cc
                this->RainCloud = t3dCreateParticleCloud(g_pDisplay->World, this->RainCloudDefinition, particlePosition, this->RainSCloud, this->RainWCloud);   // 0x007f98cc
                this->RainActive = 1;
                g_pEqSoundManager->EmitterSetRaining(1); // 0x004d61c8
            } else if (this->WeatherType == 2) {
                g_pEverQuest->dsp_chat( (char*)(// 0x005380fd
                    (int)g_pStringTable->getString(STR_IT_BEGINS_TO_SNOW, 0))); // 0x007f9490; 0x00550efe
                t3dSetRainColor(0);   // 0x007f9b88
                g_pDisplay->SnowSCloud = t3dCreateParticleCloud(g_pDisplay->World, g_pDisplay->SnowSCloudDefinition, particlePosition, 0, 0);   // 0x007f98cc
                g_pDisplay->SnowWCloud = t3dCreateParticleCloud(g_pDisplay->World, g_pDisplay->SnowWCloudDefinition, particlePosition, 0, 0);   // 0x007f98cc
                g_pDisplay->SnowCloud = t3dCreateParticleCloud(g_pDisplay->World, g_pDisplay->SnowCloudDefinition, particlePosition, g_pDisplay->SnowSCloud, g_pDisplay->SnowWCloud);   // 0x007f98cc
                g_pDisplay->SnowActive = 1;
                g_pEqSoundManager->EmitterSetWind(1); // 0x004d61e0
            }
        }
        this->WeatherChanging = 0;
        return;
    }

    {
        unsigned int currentTime = this->GameTimeMs;
        if (currentTime < this->NextWeatherFadeTime) return;
        if (this->WeatherStarting == 0) {
            this->NextWeatherFadeTime = currentTime - 1;
            cloudDensityStep = 3;
            if (this->WeatherFade > 0x100) this->WeatherFade = 0x100;
        } else {
            this->NextWeatherFadeTime = currentTime + 1;
            cloudDensityStep = 2;
            if (this->WeatherFade > 0xff) this->WeatherFade = 0xff;
        }
        this->WeatherFade = this->WeatherFade + (short)cloudDensityStep;
        float fogStart;
        float fogEnd;
        if (this->WeatherStarting == 1) {
            cloudDensity = (int)this->WeatherFade;
            fogStart = 0.0f;
            float inverseDensity = 256.0f - (float)cloudDensity;
            if (inverseDensity < 1.0f) inverseDensity = 1.0f;
            if (inverseDensity == 254.0f) {
                this->FogStartStep = (this->FogStart / (256.0f / cloudDensityStep)) * *(float*)&g_0x00799660;
                if (this->FogEnd <= 550.0f) {
                    this->FogEndStep = 0.0f;
                } else {
                    this->FogEndStep = ((this->FogEnd - 550.0f) / (256.0f / cloudDensityStep)) * *(float*)&g_0x00799660;
                }
            }
            if (this->FogStart <= 0.0f) {
                this->FogStart = 0.0f;
            } else {
                fogStart = this->FogStart - this->FogStartStep;
                if (fogStart < 100.0f) fogStart = 0.0f;
            }
            if (this->FogEnd > 550.0f) fogEnd = this->FogEnd - this->FogEndStep;
            else fogEnd = this->FogEnd;
            SetFog(1, fogStart, fogEnd, this->FogRed, this->FogGreen, this->FogBlue); // 0x004add26
        } else {
            if (this->WeatherFade == 1) {
                this->FogStartStep = this->FogStartStep * 1.5f;
                this->FogEndStep = this->FogEndStep * 1.5f;
            }
            SetFog(1, this->FogStartStep + this->FogStart, this->FogEndStep + this->FogEnd, this->FogRed, this->FogGreen, this->FogBlue); // 0x004add26
        }
    }
}
