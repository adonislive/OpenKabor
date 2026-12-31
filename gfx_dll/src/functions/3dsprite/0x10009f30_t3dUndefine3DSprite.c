/* 0x10009f30 t3dUndefine3DSprite: frees a definition and its default instance when nothing else uses them, with the polygons, how they are
   drawn and the collision volume. The polygons' simple sprites have one user less, and are freed when that was the last. Gives 0, or
   -49852 while one of the two is still used. */
#include "3dsprite.h"

int __cdecl t3dUndefine3DSprite(T3D_WORLD* world, Sprite3DDefinition* definition)   /* 0x10009f30 */
{
    Sprite3D* sprite;
    T3D_RENDERINFO* info;
    T3D_POLYGON* face;
    int result;

    sprite = definition->defaultInstance;
    if (definition->shareCount != 1 || sprite->shareCount != 1)
        return -49852;
    t3dDestroyVolume(world, sprite->collisionVolume);
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    _t3dRemoveItemFromList(world, sprite);
    info = sprite->renderInfo + definition->numPolygons;
    while (info-- > sprite->renderInfo) {
        if (info->simpleSprite && info->simpleSprite->type) {
            t3dUnshareObject(info->simpleSprite);
            t3dDestroySimpleSprite(world, info->simpleSprite);
        }
        if (info->uvList)
            t3dFreeMemory(info->uvList);
    }
    t3dFreeMemory(sprite->renderInfo);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    result = _t3dRemoveItemFromList(world, definition);
    face = definition->polygons + definition->numPolygons;
    while (face-- > definition->polygons)
        t3dFreeMemory(face->vertexIndexList);
    t3dFreeMemory(definition->polygons);
    if (definition->normals)
        t3dFreeMemory(definition->normals);
    t3dFreeMemory(definition->vertices);
    if (definition->tag)
        t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    return result;
}
