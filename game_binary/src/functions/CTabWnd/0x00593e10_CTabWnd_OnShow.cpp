#include "CTabWnd.h"
// 0x00593e10 CTabWnd::OnShow (Mac, MMOBUGS OnShow()): UpdatePage 0x00593e20; returns 0

#pragma optimize("t", on)
// 0x00593e10
int CTabWnd::OnShow()
{
    UpdatePage(); // 0x00593e20
    return 0;
}
#pragma optimize("", on)
