/* 0x1002ff00 t3dParseReadWorldFromFile: t3dParseReadWorld 0x1002ff60 without a palette and a callback. Gives what that gives. */
#include "T3dparse.h"

int __cdecl t3dParseReadWorldFromFile(const char* name, T3D_WORLD* world, FastFilePack* pack, unsigned int flags)   /* 0x1002ff00 */
{
    return t3dParseReadWorld(name, world, pack, 0, flags, 0, 0);
}
