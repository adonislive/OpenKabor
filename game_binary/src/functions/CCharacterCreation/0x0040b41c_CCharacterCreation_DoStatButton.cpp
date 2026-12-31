#include "CCharacterCreation.h"

// 0x0040b41c CCharacterCreation_DoStatButton
// MMOBUGS's list's name only (EQClasses.h:1062, void DoStatButton(int)); ours: MaxOutStatPoints. It adds the points
// left to stat n, up to its maximum, keeps the rest, then calls UpdateScreenZeroButtons 0x0040c21a.
// Caller: WndNotification 0x0040b46f.


void CCharacterCreation::DoStatButton(int statIndex)
{
    short avail = (short)AvailablePoints;
    *StatPtrs[statIndex] += avail;
    AvailablePoints = 0;
    int curVal = *StatPtrs[statIndex];
    int maxVal = StatMaxValues[statIndex];
    if (curVal > maxVal) {
        AvailablePoints = curVal - maxVal;
        *StatPtrs[statIndex] = (short)StatMaxValues[statIndex];
    }
    UpdateScreenZeroButtons(0); // 0x0040c21a
}
