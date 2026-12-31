/* 0x10009750 t3dCreate2DSprite: makes a 2D sprite of a definition: a copy of its default instance, without a tag, and with a collision
   volume of its own (a copy of the one given or, without one, of the default instance's). Its next frame is due one update interval from
   now, and the definition has one user more. Gives 0 for a collision volume of a type that t3dDuplicateVolume
   0x10024ef0 does not know. */
#include "2dsprite.h"

Sprite2D* __cdecl t3dCreate2DSprite(T3D_WORLD* world, Sprite2DDefinition* definition, Volume* volume)   /* 0x10009750 */
{
    Sprite2D* sprite;

    sprite = (Sprite2D*)t3dAllocateMemory(sizeof(Sprite2D));
    if (sprite) {
        *sprite = *definition->defaultInstance;
        sprite->tag = 0;
        sprite->flags = 0;
        sprite->shareCount = 0;
        sprite->nextUpdateTime = sprite->updateInterval + world->time;
        if (!volume)
            sprite->collisionVolume = t3dDuplicateVolume(world, definition->defaultInstance->collisionVolume);
        else
            sprite->collisionVolume = t3dDuplicateVolume(world, volume);
        if (!sprite->collisionVolume) {
            t3dFreeMemory(sprite);
            return 0;
        }
        if (_t3dAddItemToList(world, sprite)) {
            t3dFreeMemory(sprite);
            return 0;
        }
        sprite->definition->shareCount++;
    }
    return sprite;
}
