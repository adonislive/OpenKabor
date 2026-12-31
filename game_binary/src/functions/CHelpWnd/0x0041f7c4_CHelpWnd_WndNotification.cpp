#include "CXWnd.h"
#include "CSidlScreenWnd.h"
#include "CHelpWnd.h"
#include "CStmlWnd.h"

// 0x0041f7c4 CHelpWnd_WndNotification


#include "CXStr.h"





int CHelpWnd::WndNotification(CXWnd* controlId, unsigned int notificationType, void* data)   // 0x0041f7c4
{
    if (notificationType == 1) {
        if ((int)controlId == (int)(void*)BackButton) {
            if (Display != 0) {
                Display->GoToBackHistoryLink(); // 0x00589080
            }
            if (BackButton != 0 && Display != 0) {
                int b = (Display->*(int (CStmlWnd::*)())&CStmlWnd::CanGoBackward)();   // 0x00589100 (definer returns bool)
                BackButton->IsEnabled = (unsigned char)b;
            }
            return 0;
        }
        if ((int)controlId == (int)Contents) {
            if (Display != 0) {
                Display->LoadPage(CXStr((char*)&SzFile), (ESTMLTargetValue)0, 0);   // 0x005889b0
            }
            return 0;
        }
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(controlId, notificationType, data); // 0x0056e920
}
