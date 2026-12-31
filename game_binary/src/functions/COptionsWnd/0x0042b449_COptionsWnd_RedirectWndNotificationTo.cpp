#include "COptionsWnd.h"
// 0x0042b449 COptionsWnd_RedirectWndNotificationTo
// It passes a notification to the given page's handler. RedirectWndNotificationTo(CPageWnd*, CXWnd*, unsigned int, void*) is the name and
// type in Mac, PPC and MMOBUGS's list (EQClasses.cpp).
int COptionsWnd::RedirectWndNotificationTo(CPageWnd* page, CXWnd* sender, unsigned int notificationType, void* notificationData)   // 0x0042b449
{
    if (page == OptionsGeneralPage) { GeneralPageWndNotification(sender, notificationType, notificationData); return 0; } // 0x0042b532
    if (page == OptionsDisplayPage) { DisplayPageWndNotification(sender, notificationType, notificationData); return 0; } // 0x0042bba3
    if (page == OptionsMousePage) { MousePageWndNotification(sender, notificationType, notificationData); return 0; } // 0x0042c2d6
    if (page == OptionsKeyboardPage) { KeyboardPageWndNotification(sender, notificationType, notificationData); return 0; } // 0x0042c41c
    if (page == OptionsChatPage) { ChatPageWndNotification(sender, notificationType, notificationData); return 0; } // 0x0042c747
    if (page == OptionsColorPage) { ColorPageWndNotification(sender, notificationType, notificationData); return 0; } // 0x0042c85b
    return -1;
}
