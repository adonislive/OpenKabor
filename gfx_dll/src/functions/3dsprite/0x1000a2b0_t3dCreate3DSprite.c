/* 0x1000a2b0 t3dCreate3DSprite: makes a 3D sprite of a definition: a copy of its default instance, without a tag, and with a collision
   volume of its own (a copy of the one given or, without one, of the default instance's). Its polygons are drawn as the default
   instance's until a setter gives it a copy of its own (copy3DSpriteRenderInfo 0x1000a810). The definition and the polygons'
   simple sprites have one user more. Gives 0 only for a volume of a type that t3dDuplicateVolume 0x10024ef0 does not know. */
#include "3dsprite.h"

Sprite3D* __cdecl t3dCreate3DSprite(T3D_WORLD* world, Sprite3DDefinition* definition, Volume* volume)   /* 0x1000a2b0 */
{
    Sprite3D* sprite;
    T3D_RENDERINFO* infos;
    T3D_RENDERINFO* info;

    sprite = (Sprite3D*)t3dAllocateMemory(sizeof(Sprite3D));
    if (sprite) {
        *sprite = *definition->defaultInstance;
        sprite->tag = 0;
        sprite->flags &= 0xc0000000;   /* the two highest stay: t3dDefineActor 0x1000b760 sets 0x80000000, which nothing reads */
        sprite->shareCount = 0;
        sprite->renderInfo = 0;
        if (!volume)
            sprite->collisionVolume = t3dDuplicateVolume(world, definition->defaultInstance->collisionVolume);
        else
            sprite->collisionVolume = t3dDuplicateVolume(world, volume);
        if (!sprite->collisionVolume) {
            t3dFreeMemory(sprite);
            return 0;
        }
        if (_t3dAddItemToList(world, sprite)) {
            t3dFreeMemory(sprite->renderInfo);
            t3dFreeMemory(sprite);
            return 0;
        }
        infos = definition->defaultInstance->renderInfo;
        info = infos + definition->numPolygons;
        while (info-- > infos) {
            if (info->simpleSprite && info->simpleSprite->type)
                t3dShareObject(info->simpleSprite);
        }
        definition->shareCount++;
    }
    return sprite;
}
