#include "CActionsWnd.h"
#include "CTabWnd.h"
// 0x00402ae1 CActionsWnd_Activate
// __thiscall(int tabIndex) RET 4
// PATTERN: DEC+JZ chain from switch (see 0x0042d134 CPetInfoWnd_GetButton twin)

#include "CXWnd.h"


void CActionsWnd::Activate(int tabIndex)   // 0x00402ae1
{
    CPageWnd* page;
    switch (tabIndex) {
        case 1: page = ActionsAbilitiesPage; break;
        case 2: page = ActionsCombatPage; break;
        case 3: page = ActionsSocialsPage; break;
        default: page = ActionsMainPage; break;
    }
    ActionsSubwindows->SetPage(page, 1); // 0x00593ad0
    RedirectActivateTo(page);
    Show(1, 1); // 0x00572310
    Activated = 1;
    KeyMapUpdated(); // 0x00402e45
}
