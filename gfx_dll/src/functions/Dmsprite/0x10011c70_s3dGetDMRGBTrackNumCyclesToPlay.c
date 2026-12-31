/* 0x10011c70 s3dGetDMRGBTrackNumCyclesToPlay: how many cycles it plays; 0 or less: no end. t3dGetCompositeSpriteDefinitionDefaultInstance
   has the same code; the linker kept one copy. */
#include "Dmsprite.h"

int __cdecl s3dGetDMRGBTrackNumCyclesToPlay(DMRGBTrack* track)   /* 0x10011c70 */
{
    return track->timing.numCyclesToPlay;
}
