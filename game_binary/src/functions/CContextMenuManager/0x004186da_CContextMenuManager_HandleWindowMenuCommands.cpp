#include "CXWndManager.h"
#include "CQuantityWnd.h"
#include "CColorPickerWnd.h"
#include "CContextMenuManager.h"
// 0x004186da CContextMenuManager_HandleWindowMenuCommands
// Mac (__ZN19CContextMenuManager24HandleWindowMenuCommandsEP5CXWndi), PPC
// (HandleWindowMenuCommands__19CContextMenuManagerFP5CXWndi) and MMOBUGS's list (EQClasses.h:1366); ours:
// HandleContextMenuAction. It carries out the window menu's commands 10-16: background type, tint (the colour picker),
// the two alpha levels (the quantity window), minimize, hide, lock. Caller: CSidlScreenWnd::WndNotification 0x0056e920.
// member function, ECX=this, 2 stack params (the window, the action), RET 8



int CContextMenuManager::HandleWindowMenuCommands(CXWnd* wnd, int action)   // 0x004186da
{
    if (wnd == 0)
        goto ret0;

    switch (action) {
    case 10:
        wnd->BGType = (wnd->BGType == 1) + 1;
        return 1;
    case 11:
        ActiveMenu = wnd;
        ActiveMode = 0xb;
        g_pColorPickerWnd->Activate((int)this, wnd->BGTint);   // 0x0063d62c; 0x00414f2a
        return 1;
    case 12:
        ActiveMenu = wnd;
        ActiveMode = 0xc;
        g_pQuantityWnd->Activate(this, 0x64,   // 0x0063d658; 0x0042f28a
            (wnd->UnfadedAlpha * 100) / 0xff, -1, -1, 0);
        return 1;
    case 13:
        ActiveMenu = wnd;
        ActiveMode = 0xd;
        g_pQuantityWnd->Activate(this, 0x64,   // 0x0063d658; 0x0042f28a
            (wnd->FadedAlpha * 100) / 0xff, -1, -1, 0);
        return 1;
    case 14:
        g_pCXWndManager->OnWindowMinimizeBox(wnd); // 0x00809db4; 0x0059fce0
        return 1;
    case 15:
        g_pCXWndManager->OnWindowCloseBox(wnd); // 0x00809db4; 0x0059fc50
        return 1;
    case 16:
        if (wnd->IsLocked == 0) {
            if (wnd->LockEnable == 0)
                return 1;
            wnd->IsLocked = 1;
            return 1;
        }
        if (wnd->LockEnable == 0)
            return 1;
        wnd->IsLocked = 0;
        return 1;
    }

ret0:
    return 0;
}
