#include "CPlayerWnd.h"

// 0x0042ef01 CPlayerWnd::WndNotification
#pragma optimize("y", off)
int CPlayerWnd::WndNotification(CXWnd* controlId, unsigned int notificationType, void* data)   // 0x0042ef01
{
    if (notificationType == 0x13 && (int)data == 0x32) {
        ShowPetHP ^= 1;
        UpdateContextMenu(); // 0x0042f03f
        return 0;
    }
    return CSidlScreenWnd::WndNotification(controlId, notificationType, data);   // 0x0056e920 (the base-class member, called directly)
}
#pragma optimize("y", on)
