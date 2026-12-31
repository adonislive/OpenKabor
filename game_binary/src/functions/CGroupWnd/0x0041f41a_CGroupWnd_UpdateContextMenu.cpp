#include "CGroupWnd.h"


// 0x0041f41a CGroupWnd_UpdateContextMenu
// MMOBUGS's list's name only (EQClasses.h:2152, void UpdateContextMenu(void)); Mac and PPC have no such name. Ours:
// CheckMenuItem, label CContextMenu_CheckMenuItem. It checks or unchecks the pet-display item of the window's own menu by
// ShowPets (CContextMenu::CheckMenuItem 0x00417ae8). Callers: WndNotification 0x0041f20b, CreateLocalMenu 0x0041f30d.
#include "CContextMenu.h"
void CGroupWnd::UpdateContextMenu()   // 0x0041f41a
{
    LocalMenu->CheckMenuItem(ShowPetsMenuItem, ShowPets, 0); // 0x00417ae8
}
