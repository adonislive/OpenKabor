/* 0x10014b20 s3dSetDMSpriteDMRGBTrack: gives a sprite another DM RGB track, which changes the colors of its points (0: none). The old
   one has one user less, the new one one more; neither is freed. `world` is not used. Gives 0. */
#include "Dmsprite.h"

int __cdecl s3dSetDMSpriteDMRGBTrack(T3D_WORLD* world, S3D_DMSPRITEINSTANCE* sprite, DMRGBTrack* track)   /* 0x10014b20 */
{
    if (sprite->dmRGBTrack)
        t3dUnshareObject(sprite->dmRGBTrack);
    sprite->dmRGBTrack = track;
    if (track)
        t3dShareObject(track);
    return 0;
}
