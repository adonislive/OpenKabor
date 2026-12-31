/* 0x1000afa0 s3dGetDMRGBTrackPlaySpeed: its speed; 1 is one frame in each update interval. t3dGet3DSpriteDefinitionBoundingRadius has
   the same code; the linker kept one copy. */
#include "Dmsprite.h"

float __cdecl s3dGetDMRGBTrackPlaySpeed(DMRGBTrack* track)   /* 0x1000afa0 */
{
    return track->timing.playSpeed;
}
