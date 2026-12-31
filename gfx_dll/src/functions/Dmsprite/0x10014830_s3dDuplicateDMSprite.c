/* 0x10014830 s3dDuplicateDMSprite: makes a copy of a sprite, with a collision volume of its own (a copy of the one given or, without
   one, of the sprite's); 0 only for a volume of a type that t3dDuplicateVolume 0x10024ef0 does not know. The tag, the flags and the
   constant ambient color are not copied: the copy's flags are 0 and its color is black. */
#include "Dmsprite.h"

S3D_DMSPRITEINSTANCE* __cdecl s3dDuplicateDMSprite(T3D_WORLD* world, S3D_DMSPRITEINSTANCE* sprite, Volume* volume)   /* 0x10014830 */
{
    S3D_DMSPRITEINSTANCE* copy = (S3D_DMSPRITEINSTANCE*)t3dAllocateMemory(sizeof(S3D_DMSPRITEINSTANCE));

    if (copy) {
        copy->type = 0x48;
        copy->number = 0;
        copy->tag = 0;
        copy->flags = 0;
        copy->shareCount = 0;
        copy->centerOffset = sprite->centerOffset;
        copy->definition = sprite->definition;
        copy->materialPalette = sprite->materialPalette;
        copy->dmTrack = sprite->dmTrack;
        copy->dmRGBTrack = sprite->dmRGBTrack;
        if (!volume)
            copy->collisionVolume = t3dDuplicateVolume(world, sprite->collisionVolume);
        else
            copy->collisionVolume = t3dDuplicateVolume(world, volume);
        if (!copy->collisionVolume) {
            t3dFreeMemory(copy);
            return 0;
        }
        if (_t3dAddItemToList(world, copy)) {
            t3dDestroyVolume(world, copy->collisionVolume);
            t3dFreeMemory(copy);
            return 0;
        }
        t3dShareObject(copy->definition);
        if (copy->materialPalette)
            t3dShareObject(copy->materialPalette);
        if (copy->dmTrack)
            t3dShareObject(copy->dmTrack);
        if (copy->dmRGBTrack)
            t3dShareObject(copy->dmRGBTrack);
    }
    return copy;
}
