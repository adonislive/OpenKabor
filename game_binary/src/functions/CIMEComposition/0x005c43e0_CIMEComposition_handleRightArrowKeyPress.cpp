// 0x005c43e0 CIMEComposition::handleRightArrowKeyPress (our name; MMOBUGS and Mac have no member for it): sends the edit window the
// Right key (scan code 0xCD, flags 1) through CEditWnd::HandleKeyboardMsg 0x005a3010 and returns 0; with no window returns 1
#pragma optimize("t", on)
#include "CEditWnd.h"
#include "CIMEComposition.h"
int CIMEComposition::handleRightArrowKeyPress()   // 0x005c43e0
{
    if (EditWnd) {
        EditWnd->HandleKeyboardMsg(0xcd, 1, 1);
        return 0;
    }
    return 1;
}
