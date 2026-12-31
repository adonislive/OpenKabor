// 0x005c43a0 CIMEComposition::handleDownArrowKeyPress (our name; MMOBUGS and Mac have no member for it): sends the edit window the
// Down key (scan code 0xD0, flags 1) through CEditWnd::HandleKeyboardMsg 0x005a3010 and returns 0; with no window returns 1
#pragma optimize("t", on)
#include "CEditWnd.h"
#include "CIMEComposition.h"
int CIMEComposition::handleDownArrowKeyPress()   // 0x005c43a0
{
    if (EditWnd) {
        EditWnd->HandleKeyboardMsg(0xd0, 1, 1);
        return 0;
    }
    return 1;
}
