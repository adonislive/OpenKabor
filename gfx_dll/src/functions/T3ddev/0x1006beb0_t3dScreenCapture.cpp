/* 0x1006beb0 t3dScreenCapture: writes the picture that is being drawn into a .bmp file of this name. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "d3dx8.h"

extern "C" void t3dScreenCapture(const char* name)
{
    D3DXSaveSurfaceToFileA(name, D3DXIFF_BMP, _t3dgGlobals.device.pBackBuffer, NULL, NULL);
}
