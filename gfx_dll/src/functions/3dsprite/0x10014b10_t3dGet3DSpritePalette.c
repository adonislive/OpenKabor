/* 0x10014b10 t3dGet3DSpritePalette: the palette of a 3D sprite, or 0. Nothing in the DLL draws with it. s3dGetDMSpriteDMRGBTrack has the same
   code; the linker kept one copy. */
#include "3dsprite.h"

void* __cdecl t3dGet3DSpritePalette(Sprite3D* sprite)   /* 0x10014b10 */
{
    return sprite->palette;
}
