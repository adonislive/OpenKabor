#include "CSidlScreenWnd.h"
#include "CPlayerNotesWnd.h"
#include "CEditWnd.h"

// 0x0042e981 CPlayerNotesWnd_WndNotification
extern "C" char g_0x005fc0cc;

#include "CXStr.h"




#pragma optimize("y", off)
int CPlayerNotesWnd::WndNotification(CXWnd* wnd, unsigned int msg, void* data)   // 0x0042e981
{
    if (msg == 6 && PlayerNotesInput) {
        PlayerNotesInput->ReplaceSelection(CXStr(&g_0x005fc0cc), 1); // 0x005a3f00
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification((CXWnd*)(((int*)wnd)), msg, data); // 0x0056e920
}
#pragma optimize("", on)
