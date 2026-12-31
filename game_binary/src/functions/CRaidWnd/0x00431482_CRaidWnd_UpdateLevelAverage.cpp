#include "CXWnd.h"
#include "CRaidWnd.h"
// 0x00431482 CRaidWnd_UpdateLevelAverage
// Mac (__ZN8CRaidWnd18UpdateLevelAverageEi) and PPC (UpdateLevelAverage__8CRaidWndFi), same signature, and MMOBUGS's
// list (EQClasses.h:3860, EQClasses.cpp:2531); ours: UpdateRaidWindowLevelDisplay. It writes the raid's level average
// into LevelAverageLabel. Caller: CRaid::UpdateLevelAverage 0x0049eaf5, the raid's own member of the same name.

#include "Interlocked.h"

#include "CXStr.h"



void CRaidWnd::UpdateLevelAverage(int avg)   // 0x00431482
{
    CXStr str;
    ((CXStr*)(&str))->PrintString("%d", avg); // 0x00578110
    ((CXWnd*)LevelAverageLabel)->SetWindowTextA(str);
}
