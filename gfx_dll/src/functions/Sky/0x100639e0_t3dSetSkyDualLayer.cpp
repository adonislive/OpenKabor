/* 0x100639e0 t3dSetSkyDualLayer: 1: the second shell of the sky is drawn too; anything else: it is not. Gives -49858 all the same: the
   DLL's own mistake. */
// COMPILE_FLAGS: /O2
#include "Sky.h"

extern "C" int t3dSetSkyDualLayer(T3D_SKY* sky, int bDualLayer)
{
    sky->bDualLayer = bDualLayer;
    return -49858;
}
