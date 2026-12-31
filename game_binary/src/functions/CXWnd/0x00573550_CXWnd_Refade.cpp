#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)


// 0x00573550 CXWnd::Refade -- Mac Refade(): IsNotFaded = 1, MouseHoverTimer = 0. Was the stand-in stub_0x00573550::g_0x00573550
// (pinned fields); plain members now.
#include "CXWnd.h"
void CXWnd::Refade()   // 0x00573550
{
    IsNotFaded = 1;
    MouseHoverTimer = 0;
}
