/* 0x10009a60 t3dGet2DSpritePen: the pen of a 2D sprite, the number of a color in a palette. Nothing in the DLL draws with it. */
#include "2dsprite.h"

unsigned char __cdecl t3dGet2DSpritePen(Sprite2D* sprite)   /* 0x10009a60 */
{
    return sprite->renderInfo.pen;
}
