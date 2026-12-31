/* 0x100094e0 t3dUndefine2DSprite: frees a definition and its default instance when nothing else uses them; each frame's bitmap has one
   user less. Gives 0, or -49852 while one of the two is still used. */
#include "2dsprite.h"

int __cdecl t3dUndefine2DSprite(T3D_WORLD* world, Sprite2DDefinition* definition)   /* 0x100094e0 */
{
    Sprite2D* sprite;
    SpritePitch* pitch;
    SpriteHeading* heading;
    T3D_OBJECT*** frame;

    sprite = definition->defaultInstance;
    if (definition->shareCount != 1 || sprite->shareCount != 1)
        return -49852;
    t3dDestroyVolume(world, sprite->collisionVolume);
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    _t3dRemoveItemFromList(world, sprite);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    _t3dRemoveItemFromList(world, definition);
    pitch = definition->pitchViews + definition->numPitchViews;
    while (pitch-- > definition->pitchViews) {
        heading = pitch->headingViews + pitch->numHeadingViews;
        while (heading-- > pitch->headingViews) {
            frame = heading->bmInfoList + definition->numFrames;
            while (frame-- > heading->bmInfoList)
                t3dUnshareObject(**frame);
            t3dFreeMemory(heading->bmInfoList);
        }
        t3dFreeMemory(pitch->headingViews);
    }
    t3dFreeMemory(definition->pitchViews);
    if (definition->tag)
        t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    return 0;
}
