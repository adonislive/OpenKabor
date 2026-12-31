/* 0x1006f440 t3dGetModeCount: how many modes (size, color format and refresh rate) the device's card has; 0 before t3dInitializeDevice
   0x1006dd80. */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

extern "C" unsigned int t3dGetModeCount(void)
{
    unsigned int count = 0;

    if (_t3dgGlobals.device.pD3D8)
        count = _t3dgGlobals.device.pD3D8->GetAdapterModeCount(_t3dgGlobals.device.entry.adapter);
    return count;
}
