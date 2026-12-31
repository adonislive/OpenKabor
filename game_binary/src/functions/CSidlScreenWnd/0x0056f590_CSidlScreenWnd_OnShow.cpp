
// 0x0056f590 CSidlScreenWnd::OnShow
// Thunk: calls StoreIniInfo (vtable index 64) and returns 0

#include "CSidlScreenWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x0056f590
int CSidlScreenWnd::OnShow()   // 0x0056f590 (virtual slot 35)
{
    StoreIniInfo();
    return 0;
}
