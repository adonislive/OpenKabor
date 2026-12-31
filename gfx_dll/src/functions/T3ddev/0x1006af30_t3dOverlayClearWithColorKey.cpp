/* 0x1006af30 t3dOverlayClearWithColorKey: fills an overlay with the color key (t3dSetColorKey 0x1006bd20). That is red and blue at first, which
   makes the overlay transparent. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dOverlayClearWithColorKey(T3D_OVERLAY* overlay)
{
    t3dOverlayClear(overlay, _t3dgGlobals.device.colorKey);
}
