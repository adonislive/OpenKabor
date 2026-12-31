/* 0x1000a5e0 t3dDestroy3DSprite: frees a 3D sprite when nothing uses it, with its collision volume and its own copy of how its polygons are
   drawn. Its definition and the polygons' simple sprites have one user less, and those simple sprites are freed when that was the last.
   Gives 0, or -49851 while it is still used. */
#include "3dsprite.h"

int __cdecl t3dDestroy3DSprite(T3D_WORLD* world, Sprite3D* sprite)   /* 0x1000a5e0 */
{
    T3D_RENDERINFO* infos;
    T3D_RENDERINFO* info;
    int result;

    if (sprite->shareCount)
        return -49851;
    sprite->definition->shareCount--;
    t3dDestroyVolume(world, sprite->collisionVolume);
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    result = _t3dRemoveItemFromList(world, sprite);
    infos = sprite->renderInfo;
    if (!infos)
        infos = sprite->definition->defaultInstance->renderInfo;
    info = infos + sprite->definition->numPolygons;
    while (info-- > infos) {
        if (info->simpleSprite && info->simpleSprite->type) {
            t3dUnshareObject(info->simpleSprite);
            t3dDestroySimpleSprite(world, info->simpleSprite);
        }
        if (info->uvList && sprite->renderInfo)
            t3dFreeMemory(info->uvList);
    }
    if (sprite->renderInfo)
        t3dFreeMemory(sprite->renderInfo);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
    return result;
}
