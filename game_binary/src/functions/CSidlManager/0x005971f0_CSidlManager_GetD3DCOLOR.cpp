// CSidlManager::GetD3DCOLOR (0x005971f0) -- 0xFF:R:G:B from the parameter's red / green / blue (+0x24 / +0x28 / +0x2C)
// (MMOBUGS EQClasses.h:3990 and Mac: static GetD3DCOLOR(const CParamRGB&))
#pragma optimize("t", on)
#include "CSidlManager.h"
#include "CParamRGB.h"   // the parameter's class

unsigned long __cdecl CSidlManager::GetD3DCOLOR(const CParamRGB& rgb)   // 0x005971f0
{
    int r = rgb.R;
    int g = rgb.G;
    int b = rgb.B;
    r |= 0xFFFFFF00;
    r <<= 8;
    r |= (g & 0xFF);
    r <<= 8;
    r |= (b & 0xFF);
    return r;
}
