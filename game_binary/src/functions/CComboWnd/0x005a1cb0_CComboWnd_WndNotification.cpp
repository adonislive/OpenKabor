#include "CListWnd.h"
#include "CComboWnd.h"
// 0x005a1cb0 CComboWnd::WndNotification (Mac, MMOBUGS): a selection in its list (message 1) hides the list (Show 0x00572310)
// and passes the message to the parent's WndNotification (slot 33, CXWnd's 0x00575470); returns 0, or -1 when the parent's fails

#pragma optimize("t", on)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"




int CComboWnd::WndNotification(CXWnd* arg0, unsigned int arg1, void* arg2)   // 0x005a1cb0
{
    int result = -1;
    CXWndManager* mgr;
    if ((CListWnd*)(int)arg0 != ListWnd) goto skip;
    if (arg1 != 1) goto skip;

    mgr = *g_ppCXWndManager;   // 0x00809c34
    if (--mgr->ActiveWndCount <= 0) {
        mgr->ActiveWnd = 0;
    }

    ((CXWnd*)(ListWnd))->Show(0, 1); // 0x00572310

    if (ParentWnd == 0) goto skip;

    if (ParentWnd->WndNotification(this, 1, arg2) < 0) goto end;

skip:
    result = 0;
end:
    return result;
}
#pragma optimize("", on)
