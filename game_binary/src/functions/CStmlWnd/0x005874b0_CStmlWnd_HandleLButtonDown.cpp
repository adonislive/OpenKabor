#include "CStmlWnd.h"
#include "CXWnd.h"
// 0x005874b0 CStmlWnd::HandleLButtonDown (Mac, MMOBUGS HandleLButtonDown(CXPoint, unsigned int); slot 13): passes the click to the
// parent (slot 13, CXWnd's 0x005752f0), then to the lines in the client clip rect (HandleLButtonDownLinesInRect 0x00587540); -100 when no
// link took it and DisableRightClick is set, else 0




#pragma optimize("t", on)
// 0x005874b0
int CStmlWnd::HandleLButtonDown(int arg1, int arg2, unsigned int arg3)   // 0x005874b0 (was CStmlWnd_h::HandleFunc(int, int, int))
{
    if (ParentWnd)
        ParentWnd->HandleLButtonDown(arg1, arg2, arg3);

    CXRect clipBuf;

    if ((this->*(int (CStmlWnd::*)(int, int, int, void*, CXRect))&CStmlWnd::HandleLButtonDownLinesInRect)(arg1, arg2, arg3, &StyledElements.PageSize, *(CXRect*)&GetClientClipRect()) == 0 && DisableRightClick) // 0x00587540; 0x00574c10; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        return -100;
    return 0;
}
#pragma optimize("", on)
