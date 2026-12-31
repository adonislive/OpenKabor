#include "CActionsWnd.h"
#include "CButtonWnd.h"
#include "CTabWnd.h"

// 0x00402fe8 CActionsWnd_SelectSkillForCombatBtn
// Twin of 0x402f8c with different offsets



void CActionsWnd::SelectSkillForCombatBtn(int abilityIndex)   // 0x00402fe8
{
    if (abilityIndex < 0 || abilityIndex >= 6)
        return;
    ActionsSubwindows->SetPage(ActionsCombatPage, 1); // 0x00593ad0
    RedirectActivateTo(ActionsCombatPage);
    SelectedSkill = abilityIndex;
    CombatPageWndNotification(CombatButton[abilityIndex], 3, 0); // 0x00403829
}
