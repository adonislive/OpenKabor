/* 0x1006bd20 t3dSetColorKey: sets the color that stands for transparent (a COLORREF); t3dOverlayClearWithColorKey 0x1006af30 fills with it. Also
   kept in the form the screen has, which nothing reads. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dSetColorKey(COLORREF color)
{
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        if (_t3dgGlobals.device.depth == 16) {
            if (_t3dgGlobals.device.b565)
                _t3dgGlobals.device.deviceColorKey = T3D_565(GetRValue(color), GetGValue(color), GetBValue(color));
            else
                _t3dgGlobals.device.deviceColorKey = T3D_1555(GetRValue(color), GetGValue(color), GetBValue(color));
        } else {
            _t3dgGlobals.device.deviceColorKey = (GetRValue(color) << 16) | (GetGValue(color) << 8) | GetBValue(color);
        }
        break;
    }
    _t3dgGlobals.device.colorKey = color;
}
