/* 0x10014ae0 s3dSetDMSpriteDMTrack: gives a sprite another DM track, which moves its points (0: none). The old one has one user less,
   the new one one more; neither is freed. `world` is not used. Gives 0. */
#include "Dmsprite.h"

int __cdecl s3dSetDMSpriteDMTrack(T3D_WORLD* world, S3D_DMSPRITEINSTANCE* sprite, DMTrack* track)   /* 0x10014ae0 */
{
    if (sprite->dmTrack)
        t3dUnshareObject(sprite->dmTrack);
    sprite->dmTrack = track;
    if (track)
        t3dShareObject(track);
    return 0;
}
