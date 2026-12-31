#include "CActionsWnd.h"

// 0x00403160 CActionsWnd_RedirectOnProcessFrameTo
// Our descriptive name: PageOnProcessFrame. It calls the given page's per-frame function (MainPageOnProcessFrame 0x00403213, AbilitiesPageOnProcessFrame 0x004035ac, CombatPageOnProcessFrame 0x00403775 or SocialsPageOnProcessFrame 0x004039f4). RedirectOnProcessFrameTo is MMOBUGS's name (EQClasses.cpp); the Mac and PPC builds have no such function.
// thiscall, 1 stack param, RET 4


int CActionsWnd::RedirectOnProcessFrameTo(CPageWnd* page)   // 0x00403160
{
    if (page == ActionsMainPage)
        MainPageOnProcessFrame(); // 0x00403213
    else if (page == ActionsAbilitiesPage)
        AbilitiesPageOnProcessFrame();
    else if (page == ActionsCombatPage)
        CombatPageOnProcessFrame(); // 0x00403775
    else if (page == ActionsSocialsPage)
        SocialsPageOnProcessFrame(); // 0x004039f4
    else
        return -1;
    return 0;
}
