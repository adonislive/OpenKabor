#include "CStmlWnd.h"
// 0x00587490 CStmlWnd::OnHScroll (Mac, MMOBUGS OnHScroll(EScrollCode, int); slot 45): CXWnd's 0x005745c0

#include "CXWnd.h"
#pragma optimize("t", on)
// 0x00587490 (was the stand-in ScrollWnd::g_0x00587490 -- the real virtual, so the vtable slot reaches it)
int CStmlWnd::OnHScroll(unsigned long a, int b)
{
    return CXWnd::OnHScroll(a, b);   // 0x005745c0 (the CXWnd member, called directly)
}
#pragma optimize("", on)
