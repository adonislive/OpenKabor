/* 0x10014930 s3dDestroyDMSprite: frees a sprite nothing uses, its collision volume, and its palette and tracks when nothing else uses
   them; its definition has one user less. Gives 0, or -49858 while the sprite is still used. */
#include "Dmsprite.h"

/* as s3dDestroyDMRGBTrack 0x10015580, which the DLL exports as s3dDestroyDMTrack too */
static __inline int destroyTrack(T3D_WORLD* world, DMRGBTrack* track)
{
    int result;

    if (track->shareCount)
        return -49858;
    t3dUnshareObject(track->definition);
    if (track->flags & 1)
        t3dRemoveEntryFromDictionary(world, track->tag);
    result = _t3dRemoveItemFromList(world, track);
    if (track->tag)
        t3dFreeMemory(track->tag);
    t3dFreeMemory(track);
    return result;
}

int __cdecl s3dDestroyDMSprite(T3D_WORLD* world, S3D_DMSPRITEINSTANCE* sprite)   /* 0x10014930 */
{
    int result;

    if (sprite->shareCount)
        return -49858;
    t3dDestroyVolume(world, sprite->collisionVolume);
    if (sprite->materialPalette) {
        t3dUnshareObject(sprite->materialPalette);
        if (!t3dGetObjectNumShares(sprite->materialPalette))
            s3dDestroyMaterialPalette(world, sprite->materialPalette);
    }
    if (sprite->dmTrack) {
        t3dUnshareObject(sprite->dmTrack);
        if (!t3dGetObjectNumShares(sprite->dmTrack))
            destroyTrack(world, (DMRGBTrack*)sprite->dmTrack);
    }
    if (sprite->dmRGBTrack) {
        t3dUnshareObject(sprite->dmRGBTrack);
        if (!t3dGetObjectNumShares(sprite->dmRGBTrack))
            destroyTrack(world, sprite->dmRGBTrack);
    }
    t3dUnshareObject(sprite->definition);
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    result = _t3dRemoveItemFromList(world, sprite);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
    return result;
}
