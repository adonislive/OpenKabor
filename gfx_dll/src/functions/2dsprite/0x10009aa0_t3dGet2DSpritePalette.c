/* 0x10009aa0 t3dGet2DSpritePalette: the palette of a 2D sprite, or 0. Nothing in the DLL draws with it. */
#include "2dsprite.h"

void* __cdecl t3dGet2DSpritePalette(Sprite2D* sprite)   /* 0x10009aa0 */
{
    return sprite->palette;
}
