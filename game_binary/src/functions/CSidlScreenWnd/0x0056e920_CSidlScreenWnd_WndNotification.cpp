#include "CContextMenuManager.h"

// 0x0056e920 CSidlScreenWnd_WndNotification
// member function, 3 stack params, message handler with switch
#pragma optimize("t", on)



#include "CSidlScreenWnd.h"

int CSidlScreenWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0056e920
{
    if (msg == 0x1b) {
        LoadSidlScreen();   // 0x0056e810
        return 0;
    }
    if (msg == 0x09) {
        StoreIniVis();
    } else if (msg == 0x21) {
        LoadIniInfo();
        return 0;
    } else if (msg == 0x13) {
        CContextMenuManager* mgr = g_pContextMenuManager;
        if (mgr) {
            mgr->HandleWindowMenuCommands(this, (int)data);   // 0x004186da
        }
        return 0;
    }
    return CXWnd::WndNotification(sender, msg, data);   // 0x00575470
}
#pragma optimize("", on)
