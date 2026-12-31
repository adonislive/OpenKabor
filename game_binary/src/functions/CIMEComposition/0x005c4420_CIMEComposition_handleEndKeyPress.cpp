// 0x005c4420 CIMEComposition::handleEndKeyPress (our name; MMOBUGS and Mac have no member for it): sends the edit window the End key
// (scan code 0xCF, flags 1) through CEditWnd::HandleKeyboardMsg 0x005a3010 and returns 0; with no window returns 1
#pragma optimize("t", on)
#include "CEditWnd.h"
#include "CIMEComposition.h"
int CIMEComposition::handleEndKeyPress()   // 0x005c4420
{
    if (EditWnd) {
        EditWnd->HandleKeyboardMsg(0xcf, 1, 1);
        return 0;
    }
    return 1;
}
