/* 0x100099a0 t3dGet2DSpriteDefinition: the definition that a 2D sprite was made of. */
#include "2dsprite.h"

Sprite2DDefinition* __cdecl t3dGet2DSpriteDefinition(Sprite2D* sprite)   /* 0x100099a0 */
{
    return sprite->definition;
}
