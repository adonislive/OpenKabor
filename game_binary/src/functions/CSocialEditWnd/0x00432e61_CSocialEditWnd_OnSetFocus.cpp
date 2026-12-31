#include "CSocialEditWnd.h"
// 0x00432e61 CSocialEditWnd_OnSetFocus (ours: SetFocusOnMatchingControl; with WndNotification 0x00432e9d, 155B)

#include "CXWnd.h"



int CSocialEditWnd::OnSetFocus(CXWnd* old)   // 0x00432e61
{
    int targetControl = (int)old;
    for (int i = 0; i < 5; i++) {
        if (targetControl == (int)LineInput[i]) {
            if ((int)LineInput[i])
                ((CXWnd*)(((CXWnd*)(int)LineInput[i])))->SetFocus(); // 0x00572290
            return 0;
        }
    }
    if (targetControl == (int)NameInput && (int)NameInput)
        ((CXWnd*)(((CXWnd*)(int)NameInput)))->SetFocus(); // 0x00572290
    return 0;
}
