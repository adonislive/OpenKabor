/* 0x100224d0 t3dSetSpriteCollisionVolume: gives a sprite another collision volume, with the function for its kind, and gives back what
   that function gives. -49858 for a kind that has no volume (no sprite (0), a blit sprite, a particle cloud definition or a string
   sprite) and for any other type. */
#include "Sprite.h"

int __cdecl t3dSet2DSpriteCollisionVolume(T3D_WORLD* world, Sprite2D* sprite, Volume* volume);           /* 0x1000af60 */
int __cdecl t3dSet3DSpriteCollisionVolume(T3D_WORLD* world, Sprite3D* sprite, Volume* volume);           /* 0x1000af60, the same code */
int __cdecl s3dSetDMSpriteCollisionVolume(T3D_WORLD* world, S3D_DMSPRITEINSTANCE* sprite, Volume* volume);           /* 0x10014bc0 */
int __cdecl t3dSetCompositeSpriteCollisionVolume(T3D_WORLD* world, CompositeSprite* sprite, Volume* volume);         /* 0x1000af60, the same code */
int __cdecl t3dSetHierarchicalSpriteCollisionVolume(T3D_WORLD* world, T3D_HIERARCHICALSPRITEINSTANCE* sprite, Volume* volume);   /* 0x10018d40 */

int __cdecl t3dSetSpriteCollisionVolume(T3D_WORLD* world, T3D_OBJECT* sprite, Volume* volume)   /* 0x100224d0 */
{
    switch (sprite->type) {
    case 0:
    case 0x08:
    case 0x4c:
    case 0x51:
        return -49858;
    case 0x0a:
        return t3dSet2DSpriteCollisionVolume(world, (Sprite2D*)sprite, volume);
    case 0x0c:
        return t3dSet3DSpriteCollisionVolume(world, (Sprite3D*)sprite, volume);
    case 0x48:
        return s3dSetDMSpriteCollisionVolume(world, (S3D_DMSPRITEINSTANCE*)sprite, volume);
    case 0x12:
        return t3dSetCompositeSpriteCollisionVolume(world, (CompositeSprite*)sprite, volume);
    case 0x14:
        return t3dSetHierarchicalSpriteCollisionVolume(world, (T3D_HIERARCHICALSPRITEINSTANCE*)sprite, volume);
    }
    return -49858;
}
