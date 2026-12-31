// 0x005c4340 CIMEComposition::handleBackspaceKeyPress (our name; MMOBUGS and Mac have no member for it): sends the edit window the
// Backspace key (scan code 0x0E) through CEditWnd::HandleKeyboardMsg 0x005a3010 and returns 0; with no window returns 1
#pragma optimize("t", on)
#include "CEditWnd.h"
#include "CIMEComposition.h"
int CIMEComposition::handleBackspaceKeyPress()   // 0x005c4340
{
    if (EditWnd) {
        EditWnd->HandleKeyboardMsg(0xe, 0, 1);
        return 0;
    }
    return 1;
}
