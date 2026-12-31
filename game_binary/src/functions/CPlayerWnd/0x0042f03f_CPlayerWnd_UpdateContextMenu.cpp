#include "CPlayerWnd.h"
// 0x0042f03f CPlayerWnd_UpdateContextMenu
// MMOBUGS's list's name only (EQClasses.h:3724, void UpdateContextMenu(void), public; EQClasses.cpp:2453, after
// CreateLocalMenu 0x0042ef32, as in ours); Mac and PPC have no such name. Ours: CheckMenuItem; the old label named
// another class. It sets the check on the window menu's item from ShowPetHP (CContextMenu::CheckMenuItem 0x00417ae8),
// the twin of CGroupWnd::UpdateContextMenu 0x0041f41a. Callers: WndNotification 0x0042ef01 (after it toggles
// ShowPetHP), CreateLocalMenu 0x0042ef32.
#include "CContextMenu.h"
void CPlayerWnd::UpdateContextMenu()   // 0x0042f03f
{
    Menu->CheckMenuItem(CheckedItem, ShowPetHP, 0); // 0x00417ae8
}
