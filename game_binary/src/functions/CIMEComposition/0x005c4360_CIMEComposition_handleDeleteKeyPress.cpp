// 0x005c4360 CIMEComposition::handleDeleteKeyPress (our name; MMOBUGS and Mac have no member for it): sends the edit window the
// Delete key (scan code 0xD3) through CEditWnd::HandleKeyboardMsg 0x005a3010 and returns 0; with no window returns 1
#pragma optimize("t", on)
#include "CEditWnd.h"
#include "CIMEComposition.h"
int CIMEComposition::handleDeleteKeyPress()   // 0x005c4360
{
    if (EditWnd) {
        EditWnd->HandleKeyboardMsg(0xd3, 0, 1);
        return 0;
    }
    return 1;
}
