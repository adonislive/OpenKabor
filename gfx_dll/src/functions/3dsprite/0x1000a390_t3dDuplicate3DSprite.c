/* 0x1000a390 t3dDuplicate3DSprite: makes a copy of a 3D sprite, without its tag, and with a collision volume of its own (a copy of the
   one given or, without one, of the sprite's). If the sprite has its own copy of how its polygons are drawn, the new one gets one too.
   The definition and the polygons' simple sprites have one user more. Gives the copy, or 0 for a collision volume of a type that
   t3dDuplicateVolume 0x10024ef0 doesn't know. Neither the DLL nor eqgame calls it.
   The DLL's own mistake: the loop that counts the simple sprites' users ends only at the start of the new sprite's own copy. Without one
   (0) it takes the default instance's and then goes on through the memory in front of them. The clean-up at `fail`, for missing memory,
   is wrong too: it goes on to the polygons not yet done, whose simple sprites lose a user they never got, and frees the original's uvs.
   But it never runs: t3dAllocateMemory 0x10081140 ends the program instead.
   A failure sets the sprite to 0 and goes to the one return at the end; with `return 0` in its place the world and the original sprite
   change registers. */
#include "3dsprite.h"

Sprite3D* __cdecl t3dDuplicate3DSprite(T3D_WORLD* world, Sprite3D* original, Volume* volume)   /* 0x1000a390 */
{
    Sprite3D* sprite;
    Sprite3DDefinition* definition;
    T3D_RENDERINFO* infos;
    T3D_RENDERINFO* info;
    T3D_POLYGON* face;
    unsigned int size;
    float* uvs;

    sprite = (Sprite3D*)t3dAllocateMemory(sizeof(Sprite3D));
    if (sprite) {
        *sprite = *original;
        sprite->tag = 0;
        sprite->flags &= 0xc0000000;   /* the two highest stay: t3dDefineActor 0x1000b760 sets 0x80000000, which nothing reads */
        sprite->shareCount = 0;
        definition = sprite->definition;
        if (!volume)
            sprite->collisionVolume = t3dDuplicateVolume(world, original->collisionVolume);
        else
            sprite->collisionVolume = t3dDuplicateVolume(world, volume);
        if (!sprite->collisionVolume) {
            t3dFreeMemory(sprite);
            sprite = 0;
            goto done;
        }
        if (original->renderInfo) {
            sprite->renderInfo = (T3D_RENDERINFO*)t3dAllocateMemory(definition->numPolygons * sizeof(T3D_RENDERINFO));
            if (!sprite->renderInfo) {
                t3dDestroyVolume(world, sprite->collisionVolume);
                t3dFreeMemory(sprite);
                sprite = 0;
                goto done;
            }
            memcpy(sprite->renderInfo, original->renderInfo, definition->numPolygons * sizeof(T3D_RENDERINFO));
        } else
            sprite->renderInfo = 0;
        if (_t3dAddItemToList(world, sprite)) {
            t3dDestroyVolume(world, sprite->collisionVolume);
            t3dFreeMemory(sprite->renderInfo);
            t3dFreeMemory(sprite);
            sprite = 0;
            goto done;
        }
        infos = sprite->renderInfo;
        if (!infos)
            infos = definition->defaultInstance->renderInfo;
        info = infos + definition->numPolygons;
        face = definition->polygons + definition->numPolygons;
        while (info-- > sprite->renderInfo) {
            face--;
            if (info->uvList && sprite->renderInfo) {
                if (face->numVertices > 0) {
                    size = face->numVertices * 2 * sizeof(float);
                    uvs = (float*)t3dAllocateMemory(size);
                    if (!uvs)
                        goto fail;
                    memcpy(uvs, info->uvList, size);
                    info->uvList = uvs;
                } else
                    info->uvList = 0;
            }
            if (info->simpleSprite && info->simpleSprite->type)
                t3dShareObject(info->simpleSprite);
        }
        sprite->definition->shareCount++;
    }
done:
    return sprite;
fail:
    while (--info >= sprite->renderInfo) {
        if (info->simpleSprite && info->simpleSprite->type)
            t3dUnshareObject(info->simpleSprite);
        if (info->uvList)
            t3dFreeMemory(info->uvList);
    }
    _t3dRemoveItemFromList(world, sprite);
    t3dDestroyVolume(world, sprite->collisionVolume);
    t3dFreeMemory(sprite->renderInfo);
    t3dFreeMemory(sprite);
    sprite = 0;
    goto done;
}
