// 0x005a3ce0 CEditWnd::GetSelEndPt (MMOBUGS; our earlier name: GetCaretEndPosition): the point of the selection's end (Caret_End; GetCharIndexPt 0x005a3a00)
#include "CEditWnd.h"
#include "CXPoint.h"
#pragma optimize("t", on)
CXPoint CEditWnd::GetSelEndPt() const {   // 0x005a3ce0
    return GetCharIndexPt(Caret_End);   // 0x005a3a00
}
