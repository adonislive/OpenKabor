/* 0x10025ef0 t3dGetWorldNumBMInfos: how many bitmaps a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumBMInfos(T3D_WORLD* world)   /* 0x10025ef0 */
{
    return world->numBMInfos;
}
