/* 0x100223e0 t3dGetSpriteDefinition: puts the definition of a sprite of any kind into *definition, 0 for no sprite (0), a blit sprite, a
   particle cloud definition or a string sprite. A blit sprite has one, but it is not given here. Gives 0, or -49858 and a definition of
   0 for any other type, such as a simple sprite (6) or a particle cloud (0x4d). */
#include "Sprite.h"

int __cdecl t3dGetSpriteDefinition(T3D_OBJECT* sprite, void** definition)   /* 0x100223e0 */
{
    int result = 0;

    switch (sprite->type) {
    case 0:
    case 0x08:
    case 0x4c:
    case 0x51:
        *definition = 0;
        break;
    case 0x0a:
        *definition = ((Sprite2D*)sprite)->definition;
        break;
    case 0x0c:
        *definition = ((Sprite3D*)sprite)->definition;
        break;
    case 0x48:
        *definition = ((S3D_DMSPRITEINSTANCE*)sprite)->definition;
        break;
    case 0x12:
        *definition = ((CompositeSprite*)sprite)->definition;
        break;
    case 0x14:
        *definition = ((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->definition;
        break;
    default:
        result = -49858;
        *definition = 0;
        break;
    }
    return result;
}
