/* 0x10014bb0 s3dIsDMRGBTrackDonePlaying: whether it is done playing. s3dGetDMSpriteCollisionVolume has the same code; the linker kept one copy. */
#include "Dmsprite.h"

int __cdecl s3dIsDMRGBTrackDonePlaying(DMRGBTrack* track)   /* 0x10014bb0 */
{
    return track->timing.donePlaying;
}
