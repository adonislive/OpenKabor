
// 0x004031a8 CActionsWnd_RedirectWndNotificationTo - thiscall, 4 stack args
// Our descriptive name: HandleTabPageNotification. It passes a notification to the given page's handler (MainPageWndNotification 0x004033a0, AbilitiesPageWndNotification 0x0040362b, CombatPageWndNotification 0x00403829 or SocialsPageWndNotification 0x00403a68). RedirectWndNotificationTo is MMOBUGS's name (EQClasses.cpp); the Mac and PPC builds have no such function.
// Dispatches tab page notifications to the appropriate page handler


#pragma optimize("y", off)  // force EBP frame
#include "CActionsWnd.h"
int CActionsWnd::RedirectWndNotificationTo(CPageWnd* page, CXWnd* sender, unsigned int notificationType, void* notificationData)   // 0x004031a8
{
    int result = -1;
    if (page == ActionsMainPage) {
        result = MainPageWndNotification(sender, notificationType, notificationData); // 0x004033a0
    } else if (page == ActionsAbilitiesPage) {
        result = AbilitiesPageWndNotification(sender, notificationType, notificationData); // 0x0040362b
    } else if (page == ActionsCombatPage) {
        result = CombatPageWndNotification(sender, notificationType, notificationData); // 0x00403829
    } else if (page == ActionsSocialsPage) {
        result = SocialsPageWndNotification(sender, notificationType, notificationData); // 0x00403a68
    }
    return result;
}
#pragma optimize("", on)
