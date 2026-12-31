#include "CDisplay.h"

// 0x004d92e3 CDisplay_IsIdleAnimation
// MMOBUGS's list (EQClasses.cpp:4738, EQOldPlayerAnimation::IsIdleAnimation(int), the third of four as here) names it; Mac's and
// PPC's strings have no name for it. Ours was isAnimationSitOrStand (the file name had no class). It returns 1 for animations
// 0x1A, 0x48 and 0x49.
char CDisplay::IsIdleAnimation(int animationId)   // 0x004d92e3
{
    if (animationId == 0x1a || (animationId > 0x47 && animationId <= 0x49))
        return 1;
    return 0;
}
