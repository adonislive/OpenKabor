#include "CSkillsSelectWnd.h"

// 0x004323fb CSkillsSelectWnd_Activate
#include "CXWnd.h"
void CSkillsSelectWnd::Activate()   // 0x004323fb
{
    if (TypesToDisplay == 0) SetTypesToDisplay(3); // 0x004325c0
    Show(1, 1); Activated = 1; } // 0x00572310
