/* 0x10021ef0 t3dGetSpriteCollisionVolume: puts the collision volume of a sprite of any kind into *volume, 0 for a kind that has none: no
   sprite (0), a blit sprite, a particle cloud definition or a string sprite. Gives 0, or -49858 and a volume of 0 for any other type,
   such as a simple sprite (6) or a particle cloud (0x4d). */
#include "Sprite.h"

int __cdecl t3dGetSpriteCollisionVolume(T3D_OBJECT* sprite, Volume** volume)   /* 0x10021ef0 */
{
    int result = 0;

    switch (sprite->type) {
    case 0:
    case 0x08:
    case 0x4c:
    case 0x51:
        *volume = 0;
        break;
    case 0x0a:
        *volume = ((Sprite2D*)sprite)->collisionVolume;
        break;
    case 0x0c:
        *volume = ((Sprite3D*)sprite)->collisionVolume;
        break;
    case 0x48:
        *volume = ((S3D_DMSPRITEINSTANCE*)sprite)->collisionVolume;
        break;
    case 0x12:
        *volume = ((CompositeSprite*)sprite)->collisionVolume;
        break;
    case 0x14:
        *volume = ((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->collisionVolume;
        break;
    default:
        result = -49858;
        *volume = 0;
        break;
    }
    return result;
}
