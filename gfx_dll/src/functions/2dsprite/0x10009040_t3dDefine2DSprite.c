/* 0x10009040 _t3dDefine2DSprite: defines a 2D sprite: makes a definition (type 9), with its own copy of the tag and of each heading's
   frame list, and its default instance (type 0x0a), drawn as `render` says. Each frame's bitmap has one user more. `pitches` and
   `volume` are not copied: they become the definition's own and are freed with it. When a 2D sprite definition has the tag already, that
   one is given back as it is. Gives 0 when something else has the tag. The other ways to 0 never come: t3dAllocateMemory 0x10081140
   ends the program without memory, and the world refuses no 2D sprite. (If a frame list could not be copied, lists would be freed that
   are not its own or are freed already.) Named as in the Mac and PPC clients, createAnimatedSprite here before; both readers of world
   files call it. */
#include "2dsprite.h"

Sprite2DDefinition* __cdecl _t3dDefine2DSprite(T3D_WORLD* world, const char* tag, unsigned int frames, unsigned int count,
    SpritePitch* pitches, float horizontal, float vertical, float depth, T3D_RENDERINFO* render, unsigned int first,
    unsigned int interval, unsigned int skip, T3D_XYZ* center, Volume* volume, float radius)   /* 0x10009040 */
{
    Sprite2DDefinition* definition;
    Sprite2D* sprite;
    SpritePitch* pitch;
    SpritePitch* other;
    SpriteHeading* headings;
    SpriteHeading* heading;
    SpriteHeading* later;
    T3D_OBJECT*** frame;
    T3D_OBJECT*** copy;
    unsigned int size;

    definition = (Sprite2DDefinition*)t3dGetPointerFromDictionary(world, tag);
    if (definition) {
        if (definition->type != 9)
            definition = 0;
    } else {
        definition = (Sprite2DDefinition*)t3dAllocateMemory(sizeof(Sprite2DDefinition));
        if (definition) {
            definition->numFrames = frames;
            definition->horizontalScale = horizontal;
            definition->verticalScale = vertical;
            definition->depthScale = depth;
            definition->type = 9;
            definition->flags = 0;
            definition->shareCount = 1;
            definition->numPitchViews = count;
            definition->boundingRadius = radius;
            definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
            if (!definition->tag) {
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            strcpy(definition->tag, tag);
            if (_t3dAddItemToList(world, definition)) {
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            if (t3dAddEntryToDictionary(world, definition) < 0) {
                _t3dRemoveItemFromList(world, definition);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            definition->pitchViews = pitches;
            count *= sizeof(SpritePitch);         /* from here on the pitches' size in bytes */
            for (pitch = (SpritePitch*)((char*)pitches + count); pitch-- > pitches; ) {
                headings = pitch->headingViews;
                for (heading = headings + pitch->numHeadingViews; heading-- > headings; ) {
                    size = frames * sizeof(T3D_OBJECT**);
                    copy = (T3D_OBJECT***)t3dAllocateMemory(size);
                    if (!copy)
                        goto fail;
                    memcpy(copy, heading->bmInfoList, size);
                    heading->bmInfoList = copy;
                }
            }
            for (pitch = (SpritePitch*)((char*)definition->pitchViews + count); pitch-- > definition->pitchViews; )
                for (heading = pitch->headingViews + pitch->numHeadingViews; heading-- > pitch->headingViews; )
                    for (frame = heading->bmInfoList + frames; frame-- > heading->bmInfoList; )
                        t3dShareObject(**frame);
            sprite = (Sprite2D*)t3dAllocateMemory(sizeof(Sprite2D));
            if (!sprite) {
                for (pitch = (SpritePitch*)((char*)definition->pitchViews + count); pitch-- > definition->pitchViews; ) {
                    for (heading = pitch->headingViews + pitch->numHeadingViews; heading-- > pitch->headingViews; ) {
                        for (frame = heading->bmInfoList + frames; frame-- > heading->bmInfoList; )
                            t3dUnshareObject(**frame);
                        t3dFreeMemory(heading->bmInfoList);
                    }
                }
                t3dRemoveEntryFromDictionary(world, tag);
                _t3dRemoveItemFromList(world, definition);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            definition->defaultInstance = sprite;
            sprite->type = 0xa;
            sprite->tag = 0;
            sprite->flags = 0;
            sprite->shareCount = 1;
            sprite->renderInfo = *render;
            sprite->renderInfo.type = 0x37;
            sprite->currentFrame = first;
            sprite->updateInterval = interval;
            sprite->skipFrames = skip;
            sprite->nextUpdateTime = 0;
            sprite->centerOffset = *center;
            sprite->definition = definition;
            sprite->renderInfo.simpleSprite = 0;
            sprite->palette = 0;
            sprite->collisionVolume = volume;
            if (_t3dAddItemToList(world, sprite)) {
                t3dFreeMemory(sprite);
                for (pitch = (SpritePitch*)((char*)definition->pitchViews + count); pitch-- > definition->pitchViews; ) {
                    for (heading = pitch->headingViews + pitch->numHeadingViews; heading-- > pitch->headingViews; ) {
                        for (frame = heading->bmInfoList + frames; frame-- > heading->bmInfoList; )
                            t3dUnshareObject(**frame);
                        t3dFreeMemory(heading->bmInfoList);
                    }
                }
                t3dRemoveEntryFromDictionary(world, tag);
                _t3dRemoveItemFromList(world, definition);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
            }
        }
    }
done:
    return definition;
fail:
    for (later = headings + pitch->numHeadingViews - 1; later > heading; later--)
        t3dFreeMemory(later->bmInfoList);
    for (other = (SpritePitch*)((char*)definition->pitchViews + count); other-- > pitch; )
        for (later = other->headingViews + other->numHeadingViews; later-- > other->headingViews; )
            t3dFreeMemory(later->bmInfoList);
    t3dRemoveEntryFromDictionary(world, tag);
    _t3dRemoveItemFromList(world, definition);
    t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    definition = 0;
    goto done;
}
