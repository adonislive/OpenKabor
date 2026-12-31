#include "CStmlWnd.h"
// 0x00587470 CStmlWnd::OnVScroll (Mac, MMOBUGS OnVScroll(EScrollCode, int); slot 44): CXWnd's 0x005744d0

#include "CXWnd.h"
#pragma optimize("t", on)
// 0x00587470 (was the stand-in ScrollWnd::g_0x00587470 -- the real virtual, so the vtable slot reaches it)
int CStmlWnd::OnVScroll(unsigned long a, int b)
{
    return CXWnd::OnVScroll(a, b);   // 0x005744d0 (the CXWnd member, called directly)
}
#pragma optimize("", on)
