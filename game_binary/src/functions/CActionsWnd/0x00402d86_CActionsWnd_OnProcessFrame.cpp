#include "CDisplay.h"
#include "CXWnd.h"
#include "CActionsWnd.h"

// 0x00402d86 CActionsWnd_OnProcessFrame
// thiscall, no stack params, plain RET




#include "CTabWnd.h"
int CActionsWnd::OnProcessFrame()   // 0x00402d86
{
    if (Activated) {
        unsigned int nextTime = (unsigned int)LastProcessTime + 200;
        if (g_pDisplay->GameTimeMs > nextTime) {
            if (ActionsSubwindows) {
                CPageWnd* page = ActionsSubwindows->GetCurrentPage(); // 0x00593760
                RedirectOnProcessFrameTo(page);   // 0x00403160
            }
            LastProcessTime = g_pDisplay->GameTimeMs;
        }
    }
    CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in ((CActionsWnd_pf_v*)this)->g_0x00573490())
    return 0;
}
