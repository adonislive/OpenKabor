#include "CXWndManager.h"

// 0x00573d10 CXWnd::GetFirstChildWnd (MMOBUGS, Mac GetFirstChildWnd() const): FirstChildWnd when HasChildren, else the manager's
// GetFirstChildWnd 0x005a0cc0
#include "CXWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer



CXWnd* CXWnd::GetFirstChildWnd() const   // 0x00573d10
{
    if (HasChildren == 1) {
        return (CXWnd*)(int)FirstChildWnd;
    }
    return (*g_ppCXWndManager)->GetFirstChildWnd(this); // 0x00809c34; 0x005a0cc0
}
