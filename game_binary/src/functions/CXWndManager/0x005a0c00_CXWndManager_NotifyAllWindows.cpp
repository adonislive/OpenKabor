#include "CXWnd.h"


// 0x005a0c00 CXWndManager::NotifyAllWindows (Mac, MMOBUGS EQClasses.h:5104 int NotifyAllWindows(CXWnd*, unsigned int, void*)): sends
// WndNotification (CXWnd's 0x00575470) with the three values to every window; -1 at the first that fails
#pragma optimize("t", on)
#include "CXWndManager.h"
int CXWndManager::NotifyAllWindows(CXWnd* sender, unsigned int msg, void* data) {   // 0x005a0c00
    int count = Windows.count;
    for (int i = 0; i < count; i++) {
        CXWnd* wnd = Windows[i];
        int result = wnd->WndNotification(sender, msg, data);   // 0x00575470
        if (result < 0)
            return -1;
    }
    return 0;
}
#pragma optimize("", on)
