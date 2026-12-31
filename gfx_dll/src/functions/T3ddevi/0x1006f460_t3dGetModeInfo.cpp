/* 0x1006f460 t3dGetModeInfo: *mode = the mode with the number index, from 0 to t3dGetModeCount 0x1006f440 - 1. The DLL's own mistake: the
   answers are the wrong way round, -49858 when it worked and 0, with *mode as it was, when there is no such mode. eqgame doesn't look at
   the answer. */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

extern "C" int t3dGetModeInfo(int index, D3DDISPLAYMODE* mode)
{
    int result = 0;
    D3DDISPLAYMODE info;

    if (_t3dgGlobals.device.pD3D8) {
        int count = _t3dgGlobals.device.pD3D8->GetAdapterModeCount(_t3dgGlobals.device.entry.adapter);

        if (index < count) {
            if (_t3dgGlobals.device.pD3D8->EnumAdapterModes(_t3dgGlobals.device.entry.adapter, index, &info) >= 0) {
                *mode = info;
                result = -49858;
            }
        }
    }
    return result;
}
