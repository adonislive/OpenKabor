/* 0x10040ed0 _t3dClearCached2DPrimSettings: forgets which texture and which kind of vertices the device was given last. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

void _t3dClearCached2DPrimSettings()
{
    s_pLast2DPrimTex = NULL;
    s_iLast2DPrimVS = -1;
}
