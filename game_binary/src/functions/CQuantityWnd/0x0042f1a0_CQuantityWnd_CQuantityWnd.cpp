#include "CSliderWnd.h"
#include "CQuantityWnd.h"
#include "CEditWnd.h"
// 0x0042f1a0 CQuantityWnd::CQuantityWnd
// SEH cookie 0x005d9758 / __EH_prolog
// Pattern: CSidlScreenWnd-derived ctor (twin: CTextEntryWnd 0x004377db)
// /O1 + /GX



#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"



// 0x0042f1a0 CQuantityWnd::CQuantityWnd
CQuantityWnd::CQuantityWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("QuantityWnd"))   // 0x005fdf50
{
    Activated = 0;
    Quantity = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        Slider = (CSliderWnd*)GetChildItem(CXStr("QTYW_Slider"));   // 0x005fdf44
        SliderInput = (CEditWnd*)(CSliderWnd*)GetChildItem(CXStr("QTYW_SliderInput"));   // 0x005fdf30
        AcceptButton = (CButtonWnd*)GetChildItem(CXStr("QTYW_Accept_Button"));   // 0x005fdf1c
        SliderInput->FilterMode = 3;
        SetZLayer(199);
        CallerWnd = 0;
    }
}
