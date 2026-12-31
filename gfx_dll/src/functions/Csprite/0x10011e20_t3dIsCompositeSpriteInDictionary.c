/* 0x10011e20 t3dIsCompositeSpriteInDictionary: 1 when a composite sprite is in the world's dictionary, where its tag leads to it; else 0.
   The DLL exports the same code as t3dIsCompositeSpriteDefinitionInDictionary and as the same test of 2D, 3D and simple sprites and of
   lights, each with its definition, and of actors, their definitions, point lights and regions. */
#include "Csprite.h"

int __cdecl t3dIsCompositeSpriteInDictionary(CompositeSprite* sprite)   /* 0x10011e20 */
{
    return sprite->flags & 1;
}
