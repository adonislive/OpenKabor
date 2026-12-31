#include "CContextMenuManager.h"
// CXWnd member layout from Zeal + MMOBUGS (59 known offsets)

// 0x005703f0 CSidlScreenWnd::HandleRButtonDown
#pragma optimize("t", on)
#include "CSidlScreenWnd.h"
// 0x005703f0
int CSidlScreenWnd::HandleRButtonDown(int x, int y, unsigned int flags) {   // 0x005703f0 (virtual slot 17; CSidlScreenWnd vtable 0x005ea98c)
    CContextMenuManager* cmgr = g_pContextMenuManager;
    if (cmgr) {
        int id = ContextMenu;
        if (id == -2) return 0;
        if (id > -1) {
            cmgr->PopupMenu(id, x, y, this); // 0x0041822d
            return 0;
        }
    }
    return CXWnd::HandleRButtonDown(x, y, flags);   // 0x005753b0 (the base-class member, called directly)
}
#pragma optimize("s", on)
