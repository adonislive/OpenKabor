#include "CXWnd.h"
#include "CGemsGameWnd.h"

// 0x0041d7ff CGemsGameWnd_WndNotification


#pragma optimize("s", on)
int CGemsGameWnd::WndNotification(CXWnd* pWnd, unsigned int msg, void* data)   // 0x0041d7ff
{
    if ((*(unsigned int*)&msg) == 1) {
        if ((int)((void*)pWnd) == (int)DoneButton) {
            Deactivate();
        } else if ((int)((void*)pWnd) == (int)StartButton) {
            Restart(); // 0x0041d2ac
            UpdateDisplay(); // 0x0041e6f2
        }
    }
    return 0;
}
#pragma optimize("", on)
