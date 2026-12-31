#include "CContextMenuManager.h"

// 0x00418325 CContextMenuManager_Flush
// MMOBUGS's list's name only (EQClasses.h:1369, void Flush(void)), by elimination: it is the one name in that list left
// without a function of ours; Mac and PPC have neither name. Ours: CloseAllContextMenus. It deactivates every open
// menu, clears the open list and hides the manager. Callers: the destructor 0x00417db2, Deactivate 0x00417e16 (all it
// does), RemoveMenu 0x00417e1b, WndNotification 0x00417f32 and HandleLButtonDown 0x00418374.
// vtable offset 0x88 = entry 34 = 35 virtuals needed

#include "CXWnd.h"
#include "CContextMenu.h"


void CContextMenuManager::Flush()   // 0x00418325
{
    int i = 0;
    while (i < OpenCount) {
        CContextMenu* menu = OpenMenus[i];
        if (menu) {
            menu->Deactivate();   // vtable slot 34
            OpenMenus[i] = 0;
        }
        i++;
    }
    OpenCount = 0;
    ActiveOpenIndex = -1;
    Show(0, 1); // 0x00572310
}
