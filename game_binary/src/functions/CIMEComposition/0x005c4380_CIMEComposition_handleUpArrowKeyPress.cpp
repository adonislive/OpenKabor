// 0x005c4380 CIMEComposition::handleUpArrowKeyPress (our name; MMOBUGS and Mac have no member for it): sends the edit window the Up
// key (scan code 0xC8, flags 1) through CEditWnd::HandleKeyboardMsg 0x005a3010 and returns 0; with no window returns 1
#pragma optimize("t", on)
#include "CEditWnd.h"
#include "CIMEComposition.h"
int CIMEComposition::handleUpArrowKeyPress()   // 0x005c4380
{
    if (EditWnd) {
        EditWnd->HandleKeyboardMsg(0xc8, 1, 1);
        return 0;
    }
    return 1;
}
