// 0x00572390 CXWnd::GetClientRect (Mac / PPC GetClientRect() const; out pointer per eqgame.exe): the hit-test rect of
// piece 2 (slot 52). Was the stand-in stub_show::g_0x00572390 with a 53-slot local vtable.
#include "CXWnd.h"
#pragma optimize("t", on)

CXRect CXWnd::GetClientRect() const   // 0x00572390
{
    return GetHitTestRect(2);
}
