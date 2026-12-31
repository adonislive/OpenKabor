#include "CActionsWnd.h"
#include "CTabWnd.h"
#include "CPageWnd.h"

// 0x00402d20 CActionsWnd_GetCurrentPageEnum
// Our descriptive name: GetCurrentTabIndex. It returns 0-3 for the current page (main, abilities, combat, socials), the value Activate 0x00402ae1 takes. GetCurrentPageEnum() const is the name in Mac, PPC and MMOBUGS's list (EQClasses.cpp).



int CActionsWnd::GetCurrentPageEnum() const   // 0x00402d20
{
    CPageWnd* currentPage;
    int tabIndex;

    tabIndex = 0;
    currentPage = ActionsSubwindows->GetCurrentPage(); // 0x00593760
    if (currentPage != ActionsMainPage) {
        if (currentPage == ActionsAbilitiesPage) {
            tabIndex = 1;
        } else if (currentPage == ActionsCombatPage) {
            tabIndex = 2;
        } else if (currentPage == ActionsSocialsPage) {
            tabIndex = 3;
        }
    }
    return tabIndex;
}
