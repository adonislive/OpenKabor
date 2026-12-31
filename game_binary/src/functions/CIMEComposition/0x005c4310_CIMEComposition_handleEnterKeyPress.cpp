// 0x005c4310 CIMEComposition::handleEnterKeyPress (our name; MMOBUGS and Mac have no member for it): with an edit window and the IME
// on (CIMEManager::imeIsOn 0x005a8b60), sends the window the Enter key (scan code 0x1C) through CEditWnd::HandleKeyboardMsg 0x005a3010
// and returns 0; otherwise returns 1
#include "CEditWnd.h"


#pragma optimize("t", on)
#include "CIMEComposition.h"
#include "CIMEManager.h"
int CIMEComposition::handleEnterKeyPress()   // 0x005c4310
{
    if (EditWnd && Owner->imeIsOn()) { // 0x005a8b60
        EditWnd->HandleKeyboardMsg(0x1c, 0, 1);
        return 0;
    }
    return 1;
}
