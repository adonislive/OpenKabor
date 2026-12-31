// 0x005c4400 CIMEComposition::handleHomeKeyPress (our name; MMOBUGS and Mac have no member for it): sends the edit window the Home
// key (scan code 0xC7, flags 1) through CEditWnd::HandleKeyboardMsg 0x005a3010 and returns 0; with no window returns 1
#pragma optimize("t", on)
#include "CEditWnd.h"
#include "CIMEComposition.h"
int CIMEComposition::handleHomeKeyPress()   // 0x005c4400
{
    if (EditWnd) {
        EditWnd->HandleKeyboardMsg(0xc7, 1, 1);
        return 0;
    }
    return 1;
}
