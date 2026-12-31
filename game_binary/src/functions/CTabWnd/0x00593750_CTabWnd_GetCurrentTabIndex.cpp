#include "CTabWnd.h"

// 0x00593750 CTabWnd::GetCurrentTabIndex (MMOBUGS int GetCurrentTabIndex() const): CurrentPage, the current tab's index (-1 for none)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CTabWnd::GetCurrentTabIndex() const   // 0x00593750
{ return CurrentPage; }
