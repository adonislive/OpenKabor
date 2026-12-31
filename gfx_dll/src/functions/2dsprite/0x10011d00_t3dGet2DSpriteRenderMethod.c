/* 0x10011d00 t3dGet2DSpriteRenderMethod: how a 2D sprite is drawn (the bits: Renderinfo.h; set by t3dSet2DSpriteRenderMethod 0x100099f0).
   t3dGetCompositeSpriteUpdateInterval has the same code; the linker kept one copy. */
#include "2dsprite.h"

unsigned int __cdecl t3dGet2DSpriteRenderMethod(Sprite2D* sprite)   /* 0x10011d00 */
{
    return sprite->renderInfo.renderMethod;
}
