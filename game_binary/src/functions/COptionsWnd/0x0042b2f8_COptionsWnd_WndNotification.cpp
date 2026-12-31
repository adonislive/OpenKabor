#include "CColorPickerWnd.h"   // g_pColorPickerWnd
// 0x0042b2f8 COptionsWnd_WndNotification

#include "COptionsWnd.h"


#include "CSidlScreenWnd.h"
int COptionsWnd::WndNotification(CXWnd* wndPtr, unsigned int notifCode, void* data)   // 0x0042b2f8
{
    if ((int)wndPtr == (int)OptionsSubwindows && notifCode == 1) {
        RedirectDeactivateTo(*(CPageWnd**)((int)data + 0xc)); // 0x0042b50f (the page being left: +0xc of the tab notification)
        return 0;
    }
    if (wndPtr == g_pColorPickerWnd && notifCode == 0x1e) {   // 0x0063d62c
        CXWnd* cpw = ColorPageWidget;
        if (!cpw)
            goto fallback;
        {
            CPageWnd* page = (CPageWnd*)cpw->ParentWnd;
            int r = RedirectWndNotificationTo(page, wndPtr, notifCode, data); // 0x0042b449
            if (r >= 0)
                return r;
        }
        goto fallback;
    }
    if (!(int)wndPtr)
        goto fallback;
    {
        CPageWnd* page = (CPageWnd*)wndPtr->ParentWnd;
        int r = RedirectWndNotificationTo(page, wndPtr, notifCode, data); // 0x0042b449
        if (r >= 0)
            return r;
    }
fallback:
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(wndPtr, notifCode, data); // 0x0056e920
}
