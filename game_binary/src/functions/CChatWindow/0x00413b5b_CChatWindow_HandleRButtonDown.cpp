#include "CXPoint.h"
#include "CChatManager.h"
// 0x00413b5b CChatWindow::HandleRButtonDown(CXPoint, unsigned int)
// field_134 is a manager; UpdateContextMenus is a thiscall on it taking this CChatWindow

#include "CContextMenu.h"
#include "CContextMenuManager.h"
struct CChatWindow;
#include "CChatWindow.h"   // the class (was a local view of CSidlScreenWnd here)


inline CChatWindow* LockedChatWindow(CChatManager* mgr)   // the manager's "always chat here" window (ChatWindows[AlwaysChatHereIndex]), or 0; an inline helper, as this function inlines it
{
    if (mgr->AlwaysChatHereIndex != -1) return mgr->ChatWindows[mgr->AlwaysChatHereIndex];
    return 0;
}


// 0x00413b5b CChatWindow::HandleRButtonDown(CXPoint, unsigned int)
// 0x00413b5b (the real virtual, so the vtable slot reaches it)
int CChatWindow::HandleRButtonDown(int x, int y, unsigned int flags)   // 0x00413b5b
{
    CChatWindow* const self = this;
    if (self->ContextMenu > -1 && self->ChatMgr) {
        self->ChatMgr->UpdateContextMenus(this); // 0x00412f9b
        int menuId = self->ContextMenuId;
        if (menuId != -1) {
            int menuIndex = self->ContextMenu;
            CContextMenu* menu = (menuIndex < g_pContextMenuManager->MenuCount && menuIndex >= 0) ? g_pContextMenuManager->Menus[menuIndex] : 0;
            void* selObj = LockedChatWindow(self->ChatMgr);
            if (selObj == (void*)this)
                (menu)->CheckMenuItem(menuId, 1, 0); // 0x00417ae8
            else
                menu->CheckMenuItem(menuId, 0, 0); // 0x00417ae8
        }
    }
    return CSidlScreenWnd::HandleRButtonDown(x, y, flags);   // 0x005703f0
}
