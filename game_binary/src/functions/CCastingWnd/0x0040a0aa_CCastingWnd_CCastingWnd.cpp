#include "CCastingWnd.h"

#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x0040a0aa CCastingWnd_CCastingWnd
CCastingWnd::CCastingWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("CastingWindow"))
{
    Activated = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
    }
}
