/* 0x10009ab0 t3dSet2DSpritePalette: gives a 2D sprite a palette, or none (0). Nothing in the DLL draws with it, and it does not count as
   a user of it. Gives 0. */
#include "2dsprite.h"

int __cdecl t3dSet2DSpritePalette(Sprite2D* sprite, void* palette)   /* 0x10009ab0 */
{
    sprite->palette = palette;
    return 0;
}
