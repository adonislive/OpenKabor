/* 0x1006c1a0 t3dD3DEnableFog: switches the device's fog on or off, unless it is so already. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dD3DEnableFog(int bEnable)
{
    enable_fog(bEnable);
}
