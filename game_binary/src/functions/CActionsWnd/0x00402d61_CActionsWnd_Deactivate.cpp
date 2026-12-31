#include "CSkillsSelectWnd.h"
#include "CActionsWnd.h"

// 0x00402d61 CActionsWnd_Deactivate

#include "CXWnd.h"



void CActionsWnd::Deactivate()   // 0x00402d61
{
    g_pSkillsSelectWnd->Deactivate();
    Show(0, 1); // 0x00572310
    Activated = 0;
}
