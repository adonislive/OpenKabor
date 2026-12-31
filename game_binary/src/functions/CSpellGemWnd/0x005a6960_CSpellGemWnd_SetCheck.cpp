
// 0x005a6960 CSpellGemWnd::SetCheck (MMOBUGS; our earlier name: setFlag): sets BrightnessBoost when it differs
// Left on purpose (measured): char, not MMOBUGS's bool: with bool the link keeps another copy
// of CXStr::Empty (0x00570af0 -> 0x0057f0c0) and the build reads 0 of 4.
#include "CSpellGemWnd.h"

#pragma optimize("t", on)
// 0x005a6960
void CSpellGemWnd::SetCheck(char flagValue)   // 0x005a6960
{
    if ((char)BrightnessBoost != flagValue)
        BrightnessBoost = flagValue;
}
#pragma optimize("", on)
