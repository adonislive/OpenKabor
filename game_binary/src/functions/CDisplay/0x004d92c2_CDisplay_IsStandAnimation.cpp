#include "CDisplay.h"

// 0x004d92c2 CDisplay_IsStandAnimation
// MMOBUGS's list (EQClasses.cpp:4735, EQOldPlayerAnimation::IsStandAnimation(int), the second of four as here) names it; Mac's
// and PPC's strings have no name for it. Ours was isStandingAnimation (the file name had no class). It returns 1 for
// animations 0x20, 0x26, 0x47 and 0x4A.
char CDisplay::IsStandAnimation(int animId)   // 0x004d92c2
{
    if (animId == 0x20 || animId == 0x26 || animId == 0x47 || animId == 0x4a)
        return 1;
    return 0;
}
