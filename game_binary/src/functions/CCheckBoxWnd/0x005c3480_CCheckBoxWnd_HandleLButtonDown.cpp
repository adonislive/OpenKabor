#include "CButtonWnd.h"

// 0x005c3480 CCheckBoxWnd::HandleLButtonDown (Mac, MMOBUGS EQClasses.h:1190; Zeal hooks it as CheckboxClick): keeps the state before
// the press, sets the button flag, toggles the box (CButtonWnd::SetCheck 0x00595790) and takes the mouse capture (the window manager's
// active window: its count 1, or one more if it already has it); returns 0

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer


#include "CCheckBoxWnd.h"

#pragma optimize("t", on)
// 0x005c3480 (the real virtual, so the vtable slot reaches it)
int CCheckBoxWnd::HandleLButtonDown(int x, int y, unsigned int flags)   // 0x005c3480
{
    CCheckBoxWnd* const self = this;
    self->PrevChecked = self->Checked;
    self->MouseButtonState |= 1;
    SetCheck(self->Checked == 0); // 0x00595790

    CXWndManager* pMgr = *g_ppCXWndManager;   // 0x00809c34
    if (pMgr->ActiveWnd != this) {
        pMgr->ActiveWndCount = 1;
        pMgr->ActiveWnd = this;
        return 0;
    }
    pMgr->ActiveWnd = this;
    pMgr->ActiveWndCount = pMgr->ActiveWndCount + 1;
    return 0;
}
#pragma optimize("", on)
