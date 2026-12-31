#include "CExploreModeWnd.h"
// 0x00419cbb CExploreModeWnd_CExploreModeWnd


#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x00419cbb CExploreModeWnd_CExploreModeWnd
CExploreModeWnd::CExploreModeWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("ExploreModeWindow"))
{
    Activated = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        CharInfoLabel = (CLabel*)GetChildItem(CXStr("EXW_CharInfoLabel"));
        ExploreModeWindow3 = (CSidlScreenWnd*)GetChildItem(CXStr("EXW_ExploreModeWindow3"));
    }
}
