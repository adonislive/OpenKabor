/* 0x10009ad0 t3dGetTrackDefaultSpeed: the speed a track starts with, below 0 for backwards. t3dGet2DSpriteDefinitionBoundingRadius has
   the same code; the linker kept one copy. */
#include "Track.h"

float __cdecl t3dGetTrackDefaultSpeed(T3D_TRACKINSTANCE* track)   /* 0x10009ad0 */
{
    return track->timing.speed;
}
