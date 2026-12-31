#include "CTabWnd.h"
// 0x00593e00 CTabWnd::OnResize (Mac, MMOBUGS OnResize(int, int)): UpdatePage 0x00593e20; returns 0

#pragma optimize("t", on)
// 0x00593e00
int CTabWnd::OnResize(int, int)
{
    UpdatePage(); // 0x00593e20
    return 0;
}
#pragma optimize("", on)
