// 0x005a1890 CComboWnd::GetItemCount (Mac, MMOBUGS; our earlier name: GetComboItemCount): its list's line count
#include "CComboWnd.h"
#include "CListWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CComboWnd::GetItemCount()   // 0x005a1890
{ return ListWnd->Lines.count; }
