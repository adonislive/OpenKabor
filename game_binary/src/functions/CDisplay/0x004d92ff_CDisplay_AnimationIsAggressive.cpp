#include "CDisplay.h"

// 0x004d92ff CDisplay_AnimationIsAggressive
// PPC (AnimationIsAggressive__8CDisplayFi) and MMOBUGS's list (EQClasses.cpp:4741, the fourth of four as here) name it; Mac's
// strings have no name for it. Ours was isMovementAnimation (the file name had no class, and it had no label line). It returns
// 1 for the combat animations (1 to 0x11, 0x20, 0x2A-0x2F, 0x4B, ...).
char CDisplay::AnimationIsAggressive(int a)   // 0x004d92ff
{
    if (a == 0x20)
        return 1;
    if (a >= 1 && a <= 0x10)
        return 1;
    if (a >= 0x2a && a <= 0x2f)
        return 1;
    if (a == 0xfe)
        return 1;
    if (a == 0x11)
        return 1;
    if (a == 0x4b)
        return 1;
    if (a == 0x22)
        return 1;
    return 0;
}
