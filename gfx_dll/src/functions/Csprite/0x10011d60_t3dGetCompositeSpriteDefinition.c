/* 0x10011d60 t3dGetCompositeSpriteDefinition: the definition that a composite sprite was made of. The DLL exports the same code as
   t3dGetCameraImageBufferWidth too. */
#include "Csprite.h"

CompositeSpriteDefinition* __cdecl t3dGetCompositeSpriteDefinition(CompositeSprite* sprite)   /* 0x10011d60 */
{
    return sprite->definition;
}
