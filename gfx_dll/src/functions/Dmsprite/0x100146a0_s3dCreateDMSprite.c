/* 0x100146a0 s3dCreateDMSprite: makes a sprite of a mesh definition, with the definition's center offset, palette and tracks and a copy
   of the volume given or, without one, of the definition's; 0 only for a volume of a type that t3dDuplicateVolume 0x10024ef0 does not
   know. The definition, the palette and the tracks have one user more. */
#include "Dmsprite.h"

S3D_DMSPRITEINSTANCE* __cdecl s3dCreateDMSprite(T3D_WORLD* world, S3D_DMSPRITEDEFINITION* definition, Volume* volume)   /* 0x100146a0 */
{
    S3D_DMSPRITEINSTANCE* sprite = (S3D_DMSPRITEINSTANCE*)t3dAllocateMemory(sizeof(S3D_DMSPRITEINSTANCE));

    if (sprite) {
        sprite->type = 0x48;
        sprite->number = 0;
        sprite->tag = 0;
        sprite->flags = 0;
        sprite->shareCount = 0;
        sprite->definition = definition;
        if (definition->data)
            sprite->centerOffset = definition->data->centerOffset;
        else
            sprite->centerOffset = definition->data2->centerOffset;
        sprite->materialPalette = 0;
        sprite->dmTrack = 0;
        sprite->dmRGBTrack = 0;
        sprite->constantAmbient.r = 0;
        sprite->constantAmbient.g = 0;
        sprite->constantAmbient.b = 0;
        sprite->collisionVolume = 0;
        if (definition->data)
            sprite->materialPalette = definition->data->materialPalette;
        else
            sprite->materialPalette = definition->data2->materialPalette;
        if (sprite->materialPalette)
            t3dShareObject(sprite->materialPalette);
        if (definition->data)
            sprite->dmTrack = definition->data->dmTrack;
        else
            sprite->dmTrack = definition->data2->dmTrack;
        if (sprite->dmTrack)
            t3dShareObject(sprite->dmTrack);
        if (definition->data)
            sprite->dmRGBTrack = definition->data->dmRGBTrack;
        else
            sprite->dmRGBTrack = definition->data2->dmRGBTrack;
        if (sprite->dmRGBTrack)
            t3dShareObject(sprite->dmRGBTrack);
        if (!volume) {
            if (definition->data)
                sprite->collisionVolume = t3dDuplicateVolume(world, definition->data->collisionVolume);
            else
                sprite->collisionVolume = t3dDuplicateVolume(world, definition->data2->collisionVolume);
        } else
            sprite->collisionVolume = t3dDuplicateVolume(world, volume);
        if (!sprite->collisionVolume)
            goto failed;
        if (_t3dAddItemToList(world, sprite))
            goto failed;
        t3dShareObject(definition);
    }
    return sprite;
failed:
    if (sprite->materialPalette)
        t3dUnshareObject(sprite->materialPalette);
    if (sprite->dmTrack)
        t3dUnshareObject(sprite->dmTrack);
    if (sprite->dmRGBTrack)
        t3dUnshareObject(sprite->dmRGBTrack);
    t3dFreeMemory(sprite);
    return 0;
}
