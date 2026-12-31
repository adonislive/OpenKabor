#include "EQGfx_Dx8.h"   // t3dSetSkyDualLayer
#include "CDisplay.h"
// 0x004b17fa CDisplay_SetSkyLayer
extern "C" int g_0x0063b920;
// 0x004b17fa
void CDisplay::SetSkyLayer(int layerMode) {
    if (layerMode)
        t3dSetSkyDualLayer(&g_0x0063b920, 1);   // 0x007f9ba4
    else
        t3dSetSkyDualLayer(&g_0x0063b920, 0);   // 0x007f9ba4
}
