/* 0x1006c190 t3dResetD3DModes: the device was reset, and its fog is off: d3d_fog_enabled_mode says so again. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dResetD3DModes(void)
{
    d3d_fog_enabled_mode = 0;
}
