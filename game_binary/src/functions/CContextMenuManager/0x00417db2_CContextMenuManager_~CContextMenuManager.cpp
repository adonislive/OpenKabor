#include "CContextMenuManager.h"
// 0x00417db2 CContextMenuManager_~CContextMenuManager - fix pad size to 0xf8 + Vf34 wrapper

#include "CXWnd.h"

typedef char CContextMenuManager_size_check[sizeof(CContextMenuManager) == 0x1148 ? 1 : -1];

// 0x00417db2 CContextMenuManager_~CContextMenuManager

CContextMenuManager::~CContextMenuManager()   // 0x00417db2
{
    Flush(); // 0x00418325
    for (int i = 0; i < MenuCount; i++) {
        RemoveMenu(i, 0); // 0x00417e1b
    }
    MenuCount = 0;
    NotifyWnd = 0;
}
