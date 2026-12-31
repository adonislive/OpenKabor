/* 0x10015200 s3dGetDMRGBTrackUpdateInterval: how many milliseconds a frame lasts at speed 1. The DLL exports the same code as
   s3dGetDMTrackUpdateInterval, t3dGet2DSpriteDefinitionDefaultInstance, t3dGetRegionUserData and t3dGetTrackDefaultNumCycles too. */
#include "Dmsprite.h"

unsigned int __cdecl s3dGetDMRGBTrackUpdateInterval(DMRGBTrack* track)   /* 0x10015200 */
{
    return track->timing.updateInterval;
}
