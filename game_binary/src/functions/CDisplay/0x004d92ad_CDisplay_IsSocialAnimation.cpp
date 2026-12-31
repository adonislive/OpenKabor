
// 0x004d92ad CDisplay_IsSocialAnimation
// MMOBUGS's list (EQClasses.cpp:4732, EQOldPlayerAnimation::IsSocialAnimation(int), a later client's class; the first of four
// as here) names it; Mac's and PPC's strings have no name for it. Ours was isAnimationTypeRunning. It tests whether the
// animation's prefix starts with S, the social animations.
#include "CDisplay.h"

// 0x004d92ad
char CDisplay::IsSocialAnimation(int animationId) {
    if (AnimationLabels[animationId][0] != 0x53)
        goto done;
    return 1;
done:
    return 0;
}
