#include "CContextMenuManager.h"
// 0x00417ce6 CContextMenuManager_CContextMenuManager
// Mac sig: CContextMenuManager::CContextMenuManager(CXWnd*, unsigned int, CXRect)

#include "CXWnd.h"


// 0x00417ce6 CContextMenuManager_CContextMenuManager
CContextMenuManager::CContextMenuManager(CXWnd* parent, unsigned int u, CXRect rect)   // on CContextMenuManager.h's class (was the local g_0x00417ce6_t: CXWnd with a declared-only virtual dtor)
    : CXWnd(parent, u, rect)   // 0x00570e20
{
    WindowStyleFlags = (WindowStyleFlags & 0xFFFFFFBF) | 0x4400;
    int i;
    for (i = 0; i < 1024; i++) Menus[i] = 0;
    MenuCount = 0;
    NotifyWnd = 0;
    for (i = 0; i < 8; i++) OpenMenus[i] = 0;
    ActiveOpenIndex = -1;
    OpenCount = 0;
    SetZLayer(0x3e7); // 0x00575690
    Show(0, 1); // 0x00572310
    ActiveMode = -1;
    ActiveMenu = 0;
    CreateDefaultMenu(); // 0x0041837e
}
