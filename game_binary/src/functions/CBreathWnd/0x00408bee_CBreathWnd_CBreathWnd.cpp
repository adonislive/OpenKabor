#include "CBreathWnd.h"

#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x00408bee CBreathWnd::CBreathWnd
CBreathWnd::CBreathWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("BreathWindow"))
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        Activated = 0;
        Init();   // 0x00408c5a
    }
}
