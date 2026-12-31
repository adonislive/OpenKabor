// 0x005a3cc0 CEditWnd::GetSelStartPt (MMOBUGS; our earlier name: GetCaretPosition): the point of the selection's start (Caret_Start; GetCharIndexPt 0x005a3a00)
#include "CEditWnd.h"
#include "CXPoint.h"
#pragma optimize("t", on)
CXPoint CEditWnd::GetSelStartPt() const {   // 0x005a3cc0
    return GetCharIndexPt(Caret_Start);   // 0x005a3a00
}
