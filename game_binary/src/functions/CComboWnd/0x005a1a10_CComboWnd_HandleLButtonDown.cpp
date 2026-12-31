#include "CXWndManager.h"
#include "CComboWnd.h"
#include "CListWnd.h"

// 0x005a1a10 CComboWnd::HandleLButtonDown (Mac, MMOBUGS; our earlier name: HandleComboWindowClick)
// Bounds-check mouse against client rect; toggle dropdown visibility; track manager click count.

#pragma optimize("t", on)

extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"



int CComboWnd::HandleLButtonDown(int mouseX, int mouseY, unsigned int unused)   // 0x005a1a10
{
    CXRect rect;
    CXRect* r = &GetClientRect();

    if (mouseX < r->left || mouseX >= r->right ||
        mouseY < r->top || mouseY >= r->bottom) {
        ((CXWnd*)ListWnd)->Show(0, 1); // 0x00572310
        return 0;
    }

    CListWnd* lw = ListWnd;
    lw->Show(lw->IsVisible == 0, 1); // 0x00572310

    if (ListWnd->IsVisible == 0) return 0;

    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    mgr->BringWndToTop(ListWnd, 1); // 0x005a0b40

    mgr = *g_ppCXWndManager;   // 0x00809c34
    CXWnd* listWnd = ListWnd;
    if (mgr->ActiveWnd != listWnd) {
        mgr->ActiveWndCount = 1;
        mgr->ActiveWnd = listWnd;
    } else {
        mgr->ActiveWnd = listWnd;
        mgr->ActiveWndCount = mgr->ActiveWndCount + 1;
    }
    return 0;
}
