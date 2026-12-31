/* 0x10018d90 t3dSetWorldKeepTexturePalettes: sets keepTexturePalettes: by its name, whether the textures' palettes are kept. The game
   sets it to 1, but nothing in the DLL reads it. Gives 0. t3dSetHierarchicalSpriteUserFrameControl has the same code; the linker kept
   one copy. */
#include "World.h"

int __cdecl t3dSetWorldKeepTexturePalettes(T3D_WORLD* world, int keep)   /* 0x10018d90 */
{
    world->keepTexturePalettes = keep;
    return 0;
}
