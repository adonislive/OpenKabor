/* 0x10041070 t3dSetRadialFloraCenter: the place the grass is drawn around. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

extern "C" void t3dSetRadialFloraCenter(float x, float y, float z)
{
    g_fFloraCenterX = x;
    g_fFloraCenterY = y;
    g_fFloraCenterZ = z;
}
