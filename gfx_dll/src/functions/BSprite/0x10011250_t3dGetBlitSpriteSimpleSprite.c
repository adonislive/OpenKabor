/* 0x10011250 t3dGetBlitSpriteSimpleSprite: the simple sprite that a blit sprite draws. The DLL exports the same code as
   t3dGet2DSpriteCurrentFrame too. */
#include "BSprite.h"

T3D_OBJECT* __cdecl t3dGetBlitSpriteSimpleSprite(BlitSprite* sprite)   /* 0x10011250 */
{
    return sprite->simpleSprite;
}
