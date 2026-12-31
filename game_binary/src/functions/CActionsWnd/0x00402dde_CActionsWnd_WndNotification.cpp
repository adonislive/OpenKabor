#include "CActionsWnd.h"
#include "CTabWnd.h"

// 0x00402dde CActionsWnd_WndNotification
// __thiscall(void* sender, int type, void* data) RET 0xC, returns int
// PATTERN: nested-call argument that pre-pushes simple args, then evaluates the call,
// then pushes EAX (right-to-left arg eval with complex arg).


struct NotifyData_wn {
    char pad[8];
    CPageWnd* newPage;   // +0x8 the page being entered (passed to RedirectActivateTo 0x004030d0)
    CPageWnd* oldPage;   // +0xc the page being left (passed to RedirectDeactivateTo 0x00403118)
};

#include "CSidlScreenWnd.h"

int CActionsWnd::WndNotification(CXWnd* sender, unsigned int notificationType, void* notificationData)   // 0x00402dde
{
    int result;
    if (((void*)sender) == ActionsSubwindows && notificationType == 1) {
        NotifyData_wn* item = (NotifyData_wn*)notificationData;
        RedirectDeactivateTo(item->oldPage); // 0x00403118
        RedirectActivateTo(item->newPage);
        result = 0;
    } else {
        if (ActionsSubwindows) {
            int r = RedirectWndNotificationTo(ActionsSubwindows->GetCurrentPage(), sender, notificationType, notificationData); // 0x00593760 ; 0x004031a8
            if (r >= 0) return r;
        }
        result = CSidlScreenWnd::WndNotification((CXWnd*)((void*)sender), notificationType, notificationData);   // 0x0056e920
    }
    return result;
}
