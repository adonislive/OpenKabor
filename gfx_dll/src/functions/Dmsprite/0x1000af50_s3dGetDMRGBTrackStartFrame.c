/* 0x1000af50 s3dGetDMRGBTrackStartFrame: the first frame. t3dGet3DSpriteCollisionVolume has the same code; the linker kept one copy. */
#include "Dmsprite.h"

int __cdecl s3dGetDMRGBTrackStartFrame(DMRGBTrack* track)   /* 0x1000af50 */
{
    return track->timing.startFrame;
}
