// 0x005c43c0 CIMEComposition::handleLeftArrowKeyPress (our name; MMOBUGS and Mac have no member for it): sends the edit window the
// Left key (scan code 0xCB, flags 1) through CEditWnd::HandleKeyboardMsg 0x005a3010 and returns 0; with no window returns 1
#pragma optimize("t", on)
#include "CEditWnd.h"
#include "CIMEComposition.h"
int CIMEComposition::handleLeftArrowKeyPress()   // 0x005c43c0
{
    if (EditWnd) {
        EditWnd->HandleKeyboardMsg(0xcb, 1, 1);
        return 0;
    }
    return 1;
}
