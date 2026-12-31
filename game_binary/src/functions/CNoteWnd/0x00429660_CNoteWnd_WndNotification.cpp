#include "CSidlScreenWnd.h"
#include "CNoteWnd.h"
// 0x00429660 CNoteWnd::WndNotification
// if (notif==1 && sender==buttonOK) { v34(); return 1; }
// return CSidlScreenWnd::WndNotification(sender, notif, data);

#include "CXStr.h"


int CNoteWnd::WndNotification(CXWnd* sender, unsigned int notif, void* data)   // 0x00429660
{
    if (notif == 1 && sender == DoneButton) {
        Deactivate();   // slot 34
        return 1;
    }
    return CSidlScreenWnd::WndNotification(sender, notif, data); // 0x0056e920
}
