/* 0x1006e640 t3dReleaseDevice: gives up the font of the FPS display, the buffers and the fonts, asks for a window in the colors of the
   desktop (Reset) and gives up the device and Direct3D. By the mistake in t3dInitializeDevice 0x1006dd80 it can be the game's color depth
   it asks for, and whether that worked isn't looked at. A second call finds nothing left and does no harm. Gives 0, or -1 when no device
   was ever made. */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

extern "C" int t3dReleaseDevice(void)
{
    t3dDestroyFPSOverlay();
    t3dMemoryLeakCheckOnExit();
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        if (_t3dgGlobals.device.pD3DDevice8) {
            D3DPRESENT_PARAMETERS parameters;

            _t3dgGlobals.device.pD3DDevice8->SetTexture(0, NULL);
            _t3dgGlobals.device.pD3DDevice8->SetTexture(1, NULL);
            _t3dParticleSystemReleaseBuffers();
            t3dReleaseD3DBuffers();
            _t3dInvalidateFonts();
            if (_t3dgGlobals.device.pBackBuffer) {
                _t3dgGlobals.device.pBackBuffer->Release();
                _t3dgGlobals.device.pBackBuffer = NULL;
            }
            memset(&parameters, 0, sizeof(parameters));
            parameters.Windowed = TRUE;
            parameters.SwapEffect = D3DSWAPEFFECT_DISCARD;
            parameters.BackBufferWidth = 0;
            parameters.BackBufferHeight = 0;
            parameters.BackBufferFormat = _t3dgGlobals.device.desktopDepth == 16 ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
            parameters.BackBufferCount = 0;
            parameters.MultiSampleType = D3DMULTISAMPLE_NONE;
            _t3dgGlobals.device.pD3DDevice8->Reset(&parameters);
            _t3dgGlobals.device.pD3DDevice8->Release();
            _t3dgGlobals.device.pD3DDevice8 = NULL;
        }
        if (_t3dgGlobals.device.pD3D8) {
            _t3dgGlobals.device.pD3D8->Release();
            _t3dgGlobals.device.pD3D8 = NULL;
        }
        return 0;
    }
    return -1;
}
