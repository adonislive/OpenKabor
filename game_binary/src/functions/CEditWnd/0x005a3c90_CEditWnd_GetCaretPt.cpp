#include "CEditWnd.h"
#include "CXPoint.h"
// 0x005a3c90 CEditWnd::GetCaretPt (Mac, MMOBUGS): the selection end's point when SelRevFlag is set, else its start's


#pragma optimize("t", on)
CXPoint CEditWnd::GetCaretPt() const   // 0x005a3c90
{
    if (SelRevFlag)
        return GetSelEndPt();   // 0x005a3ce0
    return GetSelStartPt();   // 0x005a3cc0
}
#pragma optimize("", on)
