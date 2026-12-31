/* 0x10011d10 t3dSetCompositeSpriteUpdateInterval: sets how long a frame of a composite sprite lasts, in milliseconds. Gives 0. The DLL
   exports the same code as t3dSetSimpleSpriteUpdateInterval too. */
#include "Csprite.h"

int __cdecl t3dSetCompositeSpriteUpdateInterval(CompositeSprite* sprite, unsigned int interval)   /* 0x10011d10 */
{
    sprite->updateInterval = interval;
    return 0;
}
