/* 0x10011a60 t3dUnshareCompositeSprite: a composite sprite has one user less. It is not freed when that was the last. Gives 0. The DLL
   exports the same code under 12 more names: t3dUnshareCompositeSpriteDefinition and the unshare of 2D, 3D and simple sprites and of
   lights, each with its definition, and of actor, polyhedron and sphere list definitions. */
#include "Csprite.h"

int __cdecl t3dUnshareCompositeSprite(CompositeSprite* sprite)   /* 0x10011a60 */
{
    sprite->shareCount--;
    return 0;
}
