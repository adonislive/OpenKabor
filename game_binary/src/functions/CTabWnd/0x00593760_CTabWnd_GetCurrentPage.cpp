
// 0x00593760 CTabWnd::GetCurrentPage (Mac, MMOBUGS CPageWnd* GetCurrentPage() const): the current tab's page (GetPageFromTabIndex
// 0x00593ec0 of GetCurrentTabIndex 0x00593750)
#include "CTabWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
CPageWnd* CTabWnd::GetCurrentPage() const   // 0x00593760
{
    return GetPageFromTabIndex(GetCurrentTabIndex()); // 0x00593ec0 ; 0x00593750
}
