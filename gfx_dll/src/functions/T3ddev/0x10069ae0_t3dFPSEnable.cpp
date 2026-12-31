/* 0x10069ae0 t3dFPSEnable: switches the display of t3dDoFPSOverlay 0x10069b70 on (1) or off (0). Gives 0. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int t3dFPSEnable(int bEnable)
{
    _t3dgGlobals.device.bFPSEnabled = bEnable;
    return 0;
}
