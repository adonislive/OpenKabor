#include "CContextMenuManager.h"
#include "CContextMenu.h"

// 0x00417ed4 CContextMenuManager_AddMenu
// thiscall, 1 stack param, no EBP frame
// Finds empty menu slot or appends, installs menu



int CContextMenuManager::AddMenu(void* menu)   // 0x00417ed4
{
    int count = MenuCount;
    int result = -1;

    for (int i = 0; i < count; i++) {
        if ((int)Menus[i] == 0) {
            result = i;
            break;
        }
    }

    if (result == -1) {
        if (count >= 0x400)
            goto done;
        result = count;
        MenuCount = count + 1;
    }

    if (result > -1) {
        Menus[result] = (CContextMenu*)menu;
        ((CContextMenu*)menu)->ParentWnd = (CXWnd*)this;   // the manager itself, not a window, in the menu's ParentWnd
        Menus[result]->HasSiblings = 0;
    }

done:
    return result;
}
