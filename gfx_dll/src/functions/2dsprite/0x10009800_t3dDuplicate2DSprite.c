/* 0x10009800 t3dDuplicate2DSprite: makes a copy of a 2D sprite, which shows the same frame, but has no tag and is not suspended, and has
   a collision volume of its own (a copy of the one given or, without one, of the sprite's). Its next frame is due one update interval
   from now, and the definition has one user more. Gives 0 for a collision volume of a type that t3dDuplicateVolume
   0x10024ef0 does not know. */
#include "2dsprite.h"

Sprite2D* __cdecl t3dDuplicate2DSprite(T3D_WORLD* world, Sprite2D* original, Volume* volume)   /* 0x10009800 */
{
    Sprite2D* sprite;

    sprite = (Sprite2D*)t3dAllocateMemory(sizeof(Sprite2D));
    if (sprite) {
        *sprite = *original;
        sprite->tag = 0;
        sprite->flags = 0;
        sprite->shareCount = 0;
        sprite->nextUpdateTime = sprite->updateInterval + world->time;
        if (!volume)
            sprite->collisionVolume = t3dDuplicateVolume(world, original->collisionVolume);
        else
            sprite->collisionVolume = t3dDuplicateVolume(world, volume);
        if (!sprite->collisionVolume) {
            t3dFreeMemory(sprite);
            return 0;
        }
        if (_t3dAddItemToList(world, sprite)) {
            t3dDestroyVolume(world, sprite->collisionVolume);
            t3dFreeMemory(sprite);
            return 0;
        }
        sprite->definition->shareCount++;
    }
    return sprite;
}
