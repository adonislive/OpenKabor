#include "CTabWnd.h"

// 0x00593740 CTabWnd::GetNumTabs (MMOBUGS int GetNumTabs() const; was ours, GetTabCount): the number of pages (Pages.count)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CTabWnd::GetNumTabs() const   // 0x00593740
{ return Pages.count; }
