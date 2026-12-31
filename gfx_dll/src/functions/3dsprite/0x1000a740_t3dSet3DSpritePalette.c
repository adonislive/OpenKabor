/* 0x1000a740 t3dSet3DSpritePalette: gives a 3D sprite a palette, or none (0). Nothing in the DLL draws with it, and it does not count as a user
   of it. Gives 0. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpritePalette(Sprite3D* sprite, void* palette)   /* 0x1000a740 */
{
    sprite->palette = palette;
    return 0;
}
