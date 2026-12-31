/* 0x10014bb0 s3dIsDMTrackDonePlaying: whether it is done playing. s3dGetDMSpriteCollisionVolume has the same code; the linker kept one copy. */
#include "Dmsprite.h"

int __cdecl s3dIsDMTrackDonePlaying(DMTrack* track)   /* 0x10014bb0 */
{
    return track->timing.donePlaying;
}
