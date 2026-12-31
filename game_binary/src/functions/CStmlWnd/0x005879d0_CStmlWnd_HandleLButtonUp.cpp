#include "CStmlWnd.h"
#include "CXWnd.h"
// 0x005879d0 CStmlWnd::HandleLButtonUp (Mac, MMOBUGS HandleLButtonUp(CXPoint, unsigned int); slot 14): passes the release to the parent
// (slot 14, CXWnd's 0x00575320), then to the lines in the client clip rect (HandleLButtonUpLinesInRect 0x00587a80; -100 when no link took
// it and DisableRightClick is set); when the window is the window manager's ActiveWnd, it stops being it and PressedElementId is cleared


#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer





#pragma optimize("t", on)
// 0x005879d0 (was the stand-in CStmlWnd_h::HandleFunc -- the real virtual, so the vtable slot reaches it)
int CStmlWnd::HandleLButtonUp(int arg1, int arg2, unsigned int arg3)
{
    int result = 0;

    if (ParentWnd)
        ParentWnd->HandleLButtonUp(arg1, arg2, arg3);

    CXRect clipBuf;

    if ((this->*(int (CStmlWnd::*)(int, int, int, void*, CXRect))&CStmlWnd::HandleLButtonUpLinesInRect)(arg1, arg2, arg3, &StyledElements.PageSize, *(CXRect*)&GetClientClipRect()) == 0 && DisableRightClick) // 0x00587a80 (the definer takes a CXPoint, the flags and its own container and rect types); 0x00574c10
        result = -100;

    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    if (mgr->ActiveWnd == this) {
        mgr->ActiveWndCount = mgr->ActiveWndCount - 1;
        if (mgr->ActiveWndCount <= 0)
            mgr->ActiveWnd = 0;
        PressedElementId = -1;
    }
    return result;
}
#pragma optimize("", on)
