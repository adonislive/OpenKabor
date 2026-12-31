/* 0x100220f0 t3dGetSpriteBoundingRadius: puts the bounding radius of a sprite's definition into *radius; an actor's scale is not in it.
   It is 0 for a kind that has none: no sprite (0), a blit sprite, a particle cloud definition or a string sprite. Gives 0, or -49858 and
   a radius of 0 for any other type, such as a simple sprite (6) or a particle cloud (0x4d). */
#include "Sprite.h"

int __cdecl t3dGetSpriteBoundingRadius(T3D_OBJECT* sprite, float* radius)   /* 0x100220f0 */
{
    S3D_DMSPRITEDEFINITION* definition;
    int result = 0;

    switch (sprite->type) {
    case 0:
    case 0x08:
    case 0x4c:
    case 0x51:
        *radius = 0.0f;
        break;
    case 0x0a:
        *radius = ((Sprite2D*)sprite)->definition->boundingRadius;
        break;
    case 0x0c:
        *radius = ((Sprite3D*)sprite)->definition->boundingRadius;
        break;
    case 0x48:
        definition = ((S3D_DMSPRITEINSTANCE*)sprite)->definition;
        if (definition->data)
            *radius = definition->data->boundingRadius;
        else
            *radius = definition->data2->boundingRadius;
        break;
    case 0x12:
        *radius = ((CompositeSprite*)sprite)->definition->boundingRadius;
        break;
    case 0x14:
        *radius = ((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->definition->boundingRadius;
        break;
    default:
        *radius = 0.0f;
        result = -49858;
        break;
    }
    return result;
}
