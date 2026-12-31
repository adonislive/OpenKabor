/* 0x1006e730 t3dDeviceSupportsResolution: 1 when the device's card has the size and color depth of resolution, one bit of
   T3DDeviceEntry.resolutions (t3dChangeDeviceResolution 0x1006e750 has the list), otherwise 0. */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

extern "C" int t3dDeviceSupportsResolution(unsigned int resolution)
{
    return (_t3dgGlobals.device.resolutions & resolution) != 0;
}
