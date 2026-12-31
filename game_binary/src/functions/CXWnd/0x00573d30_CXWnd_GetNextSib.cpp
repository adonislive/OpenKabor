#include "CXWndManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00573d30 CXWnd::GetNextSib -- PPC GetNextSib() const: NextSiblingWnd when HasSiblings, else the window manager's GetNextSib(this) 0x005a0d00.
// Was the stand-in stub_0x00573d10::g_0x00573d30 returning int.
#include "CXWnd.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer


CXWnd* CXWnd::GetNextSib() const   // 0x00573d30
{
    if (HasSiblings == 1) {
        return NextSiblingWnd;
    }
    return (*g_ppCXWndManager)->GetNextSib(this); // 0x00809c34; 0x005a0d00
}
