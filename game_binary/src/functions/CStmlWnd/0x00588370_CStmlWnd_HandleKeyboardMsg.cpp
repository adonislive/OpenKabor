#include "CStmlWnd.h"
// 0x00588370 CStmlWnd::HandleKeyboardMsg (Mac, MMOBUGS HandleKeyboardMsg(unsigned int, unsigned int, bool); slot 26): CXWnd's 0x00574ea0
#include "CXWnd.h"

#pragma optimize("t", on)


// 0x00588370 (was the stand-in CStmlWnd_588370::g_0x00588370 -- the real virtual, so the vtable slot reaches it)
int CStmlWnd::HandleKeyboardMsg(unsigned int a, unsigned int b, bool c)
{
    return CXWnd::HandleKeyboardMsg(a, b, c); // 0x00574ea0
}
