/* 0x10041090 t3dSetRadialFloraRadius: how far from that place grass is drawn. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

extern "C" void t3dSetRadialFloraRadius(float radius)
{
    g_fFloraRadiusSquared = radius * radius;
}
