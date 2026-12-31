#include "CSkillsSelectWnd.h"

// 0x004030d0 CActionsWnd_RedirectActivateTo
// Our descriptive name: SetSkillTypesForPage. For the page being entered it has CSkillsSelectWnd show that page's skill types (the abilities page: every usable skill, the combat page: only the timed skills, the main and socials pages: nothing). RedirectActivateTo is MMOBUGS's name (EQClasses.cpp).
// MainPageActivate and SocialsPageActivate (MMOBUGS's names) are both the binary's shared return-0 body at 0x00413b14; one name
// for both would let /O1 merge the two calls. SocialsPageActivate 0x00413b14 is a placed fold below; MainPageActivate's call resolves to
// _ReturnZero 0x00413b14 through dedefine.txt's rename line.


#include "CActionsWnd.h"
// 0x004030d0
int CActionsWnd::RedirectActivateTo(CPageWnd* page)   // 0x004030d0
{
    if (page == ActionsMainPage) {
        MainPageActivate();   // 0x00413b14 (no body here: dedefine.txt's rename line points this reference at _ReturnZero)
    } else if (page == ActionsAbilitiesPage) {
        AbilitiesPageActivate(); // 0x00403580
    } else if (page == ActionsCombatPage) {
        CombatPageActivate(); // 0x00403749
    } else if (page == ActionsSocialsPage) {
        SocialsPageActivate();   // 0x00413b14
    } else {
        return -1;
    }
    return 0;
}

// SocialsPageActivate (MMOBUGS's name): the second symbol at 0x00413b14, the binary's shared return-0 body; one name for both
// cases would merge them. A placed fold (compiler_generated.txt, dedefine.txt)
int CActionsWnd::SocialsPageActivate()   // 0x00413b14
{
    return 0;
}
