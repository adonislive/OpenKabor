extern const float g_0x005e854c;   // 0x005e854c .rdata 0.66f (const: the binary holds it in .rdata; defined in CDisplay_data.cpp)
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dSetPCloudDensityMultiplierAndRecalc
// 0x004a9507 CDisplay_SetPCloudDensity

// 0x004a9507
void CDisplay::SetPCloudDensity(int densityLevel) {
    float density = 1.0f;
    switch (densityLevel) {
    case 0: density = 0.0f; break;
    case 1: density = 0.33f; break;   // 0x005e84e4
    case 2: density = g_0x005e854c; break;
    case 3: density = 1.0f; break;
    }
    t3dSetPCloudDensityMultiplierAndRecalc(World, density);   // 0x007f9b50
}
