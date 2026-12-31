#include "CCompassWnd.h"

// 0x004157ca CCompassWnd_PickNewTarget
// MMOBUGS's list's name only (EQClasses.h:1287, void PickNewTarget(void)); ours: CalculateCompassNeedleVariation. It
// picks a new random NeedleTarget whose range shrinks as Sense Heading rises (0 at 200 or more). Callers: Activate
// 0x0041562a and OnProcessFrame 0x0041564d.
// thiscall, 0 stack params, no return
// Uses global CharInfo, rand(), abs()

#include <stdlib.h>  // rand, abs (the real C runtime header)
#include "EQ_PC.h"



#pragma optimize("s", on)

void CCompassWnd::PickNewTarget()   // 0x004157ca
{
    int threshold = 200;
    int skillLevel;
    if (g_pCharInfo == 0) {
        skillLevel = 1;
    } else {
        skillLevel = (int)(short)g_pCharInfo->Skills[SKILL_SENSE_HEADING];
        if (skillLevel >= threshold) {
            NeedleTarget = 0;
            return;
        }
    }
    int needleVariation = ((threshold - skillLevel) * 0x200) / threshold;
    int randomValue = rand();  // 0x005c71c0
    int needleOffset = randomValue % needleVariation - needleVariation / 2;
    NeedleTarget = needleOffset;
    int spellBookLevel = 0x33 - skillLevel / 5;
    int absNeedleOffset = abs(needleOffset);  // 0x005c7180
    if (absNeedleOffset < spellBookLevel) {
        NeedleTarget = (((NeedleTarget < 0) - 1 & 2) - 1) * spellBookLevel;
    }
}
