#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dSetGammaLevel

// 0x004a94f5 CDisplay_SetGammaCorrection

// 0x004a94f5
void CDisplay::SetGammaCorrection(float gammaLevel) { t3dSetGammaLevel(gammaLevel); }   // 0x007f9b34
