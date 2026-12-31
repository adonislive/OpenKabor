/* 0x10011d00 t3dGetCompositeSpriteUpdateInterval: how long a frame of a composite sprite lasts, in milliseconds. The DLL exports the same
   code as t3dGet2DSpriteRenderMethod and other names of other kinds. */
#include "Csprite.h"

unsigned int __cdecl t3dGetCompositeSpriteUpdateInterval(CompositeSprite* sprite)   /* 0x10011d00 */
{
    return sprite->updateInterval;
}
