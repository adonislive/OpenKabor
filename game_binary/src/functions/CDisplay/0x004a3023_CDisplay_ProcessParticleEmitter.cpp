// 0x004a3023 CDisplay_ProcessParticleEmitter
// MMOBUGS's list (EQClasses.cpp:3374, between DeleteParticleCloudInstance 0x004a3011 and SlideSwitchLeftRight 0x004a3089,
// as here) and PPC (ProcessParticleEmitter__8CDisplayFP8EQSwitch, the same signature) name it; ours was
// UpdateDoorStateBasedOnWorldTime (file label EQSwitch_UpdateDoorStateBasedOnWorldTime). It sets a type 0x35 switch's State on
// or off by the hour, as its DefaultPitch says (1: day; 2: night or clouds); its caller, ProcessSwitches 0x004a3237, then starts
// or ends that switch's particle effect: a type 0x35 switch is a particle emitter, not a door.
#include "EQSwitch.h"
#include "CDisplay.h"
#include "EQWorldData.h"
void CDisplay::ProcessParticleEmitter(EQSwitch* door)   // 0x004a3023 (was the stand-in EQSwitch_this_4a3023, whose nightFlag at +0xCF is CDisplay::WeatherCloudsOn)
{
    if (door->DefaultPitch == 0.0f)
        return;
    if (door->DefaultPitch == 2.0f) {
        if (WeatherCloudsOn) {
            door->State = 1;
            return;
        }
        unsigned char hour = g_pEQWorldData->Hour;
        if (hour < 5) {
            door->State = 1;
            return;
        }
        if (hour > 0x12) {
            door->State = 1;
            return;
        }
        door->State &= 0;
        return;
    }
    if (door->DefaultPitch != 1.0f)
        return;
    unsigned char hour = g_pEQWorldData->Hour;
    if (hour > 4 && hour < 0x13) {
        door->State = 1;
        return;
    }
    door->State &= 0;
}
