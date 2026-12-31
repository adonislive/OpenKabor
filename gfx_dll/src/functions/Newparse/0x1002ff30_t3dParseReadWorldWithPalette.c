/* 0x1002ff30 t3dParseReadWorldWithPalette: t3dParseReadWorld 0x1002ff60 without a callback. Gives what that gives. */
#include "T3dparse.h"

int __cdecl t3dParseReadWorldWithPalette(const char* name, T3D_WORLD* world, FastFilePack* pack, void* palette,
                                         unsigned int flags)   /* 0x1002ff30 */
{
    return t3dParseReadWorld(name, world, pack, palette, flags, 0, 0);
}
