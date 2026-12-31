/* 0x10009a70 t3dSet2DSpritePen: sets the pen of a 2D sprite, the number of a color in a palette. Nothing in the DLL draws with it. Gives
   0. */
#include "2dsprite.h"

int __cdecl t3dSet2DSpritePen(Sprite2D* sprite, unsigned char pen)   /* 0x10009a70 */
{
    sprite->renderInfo.pen = pen;
    return 0;
}
