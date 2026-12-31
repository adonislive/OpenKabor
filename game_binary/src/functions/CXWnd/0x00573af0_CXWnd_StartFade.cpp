
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);  // 0x005e3118 GetTickCount IAT


// 0x00573af0 CXWnd::StartFade -- MMOBugs StartFade(unsigned char, unsigned int) (not in Mac / PPC): fade state 4, start alpha =
// AlphaTransparency, end alpha / duration from the arguments, start tick = GetTickCount. Was the stand-in stub_sf::g_0x00573af0(char, int).
#include "CXWnd.h"
#pragma optimize("gty", on)
void CXWnd::StartFade(unsigned char endAlpha, unsigned int duration)   // 0x00573af0
{
    TransitionType = 4;
    FadeStartAlpha = AlphaTransparency;
    FadeEndAlpha = endAlpha;
    TransitionDuration = duration;
    FadeTickCount = GetTickCount(); // 0x005e3118 (was (*(fn_GetTickCount_sf*)&g_0x005e3118)())
}
#pragma optimize("s", on)
