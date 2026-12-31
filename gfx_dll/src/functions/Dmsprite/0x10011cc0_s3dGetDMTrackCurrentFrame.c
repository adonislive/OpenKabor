/* 0x10011cc0 s3dGetDMTrackCurrentFrame: the frame it shows. t3dGetCompositeSpriteCurrentFrame has the same code; the linker kept one copy. */
#include "Dmsprite.h"

int __cdecl s3dGetDMTrackCurrentFrame(DMTrack* track)   /* 0x10011cc0 */
{
    return track->timing.currentFrame;
}
