#include "CActionsWnd.h"
#include "CButtonWnd.h"
#include "CTabWnd.h"

// 0x00402f8c CActionsWnd_SelectSkillForAbilityBtn
// thiscall, 1 stack param (RET 4)



void CActionsWnd::SelectSkillForAbilityBtn(int abilityIndex)   // 0x00402f8c
{
    if (abilityIndex < 0 || abilityIndex >= 6)
        return;
    ActionsSubwindows->SetPage(ActionsAbilitiesPage, 1); // 0x00593ad0
    RedirectActivateTo(ActionsAbilitiesPage);
    SelectedAbility = abilityIndex;
    AbilitiesPageWndNotification(AAP_AbilityButton[abilityIndex], 3, 0); // 0x0040362b
}
