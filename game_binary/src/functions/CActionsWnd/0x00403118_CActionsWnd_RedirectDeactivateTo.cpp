
// 0x00403118 CActionsWnd_RedirectDeactivateTo
// Our descriptive name: CloseSkillsSelectForPage. For the page being left it closes the skills window and clears that page's selection (the abilities page and the combat page; the main and socials pages: nothing). RedirectDeactivateTo is MMOBUGS's name (EQClasses.cpp).
// Same pattern as RedirectActivateTo 0x004030d0: MainPageDeactivate 0x00413b14 and SocialsPageDeactivate (MMOBUGS's names) are both the shared return-0
// body at 0x00413b14. SocialsPageDeactivate is a placed fold below; MainPageDeactivate's call resolves to _ReturnZero through
// dedefine.txt's rename line.


#include "CActionsWnd.h"
int CActionsWnd::RedirectDeactivateTo(CPageWnd* page)   // 0x00403118
{
    if (page == ActionsMainPage) {
        MainPageDeactivate();   // 0x00413b14 (no body here: dedefine.txt's rename line points this reference at _ReturnZero)
    } else if (page == ActionsAbilitiesPage) {
        AbilitiesPageDeactivate();   // 0x00403590
    } else if (page == ActionsCombatPage) {
        CombatPageDeactivate();   // 0x00403759
    } else if (page == ActionsSocialsPage) {
        SocialsPageDeactivate();   // 0x00413b14
    } else {
        return -1;
    }
    return 0;
}

// SocialsPageDeactivate (MMOBUGS's name): the second symbol at 0x00413b14, the binary's shared return-0 body; one name for both
// cases would merge them. A placed fold (compiler_generated.txt, dedefine.txt)
int CActionsWnd::SocialsPageDeactivate()   // 0x00413b14
{
    return 0;
}
