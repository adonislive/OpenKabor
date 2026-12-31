/* 0x1006c090 t3dSetGammaLevel: sets how bright the screen is: 1 as it is, more is brighter. Gives 0, or -49858 when the card cannot do it. */
// COMPILE_FLAGS: /O2
#include <math.h>
#include "T3ddev.h"

extern "C" int t3dSetGammaLevel(float gamma)
{
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        if (_t3dgGlobals.device.pD3DDevice8) {
            D3DCAPS8 caps;
            D3DGAMMARAMP ramp;
            float exponent;
            unsigned int i;
            int value;

            _t3dgGlobals.device.pD3DDevice8->GetDeviceCaps(&caps);
            if (!(caps.Caps2 & D3DCAPS2_FULLSCREENGAMMA))
                return 0xFFFF3D3E;
            if (gamma == 0.0f)
                gamma = 0.0001f;
            exponent = 1.0f / gamma;
            for (i = 0; i < 256; i++) {
                float level = (float)pow(i / 256.0, exponent);
                double scaled = level * 65535.0f;

                convertFloatToInt((float)scaled, &value);
                ramp.red[i] = (WORD)value;
                ramp.green[i] = (WORD)value;
                ramp.blue[i] = (WORD)value;
            }
            _t3dgGlobals.device.pD3DDevice8->SetGammaRamp(0, &ramp);
        }
        _t3dgGlobals.device.gamma = gamma;
        break;
    }
    return 0;
}
