#include "CConfirmationDialog.h"
// 0x00415bcd CConfirmationDialog_WndNotification



#include "CSidlScreenWnd.h"
int CConfirmationDialog::WndNotification(CXWnd* p1, unsigned int p2, void* p3)   // 0x00415bcd
{
    if (p2 != 1) goto fallthrough;
    if ((int)p1 == (int)YesButton) {
        ProcessYes(); // 0x00415c27
        goto common;
    }
    if ((int)p1 == (int)NoButton) {
        ProcessNo(-1); // 0x00416070
        goto common;
    }
    if ((int)p1 == (int)Button) goto common;

fallthrough:
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(p1, p2, p3); // 0x0056e920

common:
    Deactivate();
    return 0;
}
