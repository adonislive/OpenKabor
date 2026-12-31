#include "CDisplay.h"
#include "CTabWnd.h"
// 0x0042b2a2 COptionsWnd_OnProcessFrame
#include "COptionsWnd.h"
int COptionsWnd::OnProcessFrame() {   // 0x0042b2a2
    if (Activated != 0) {
        if (g_pDisplay->GameTimeMs > Timestamp + 200) {
            if (OptionsSubwindows) {
                CPageWnd* page = OptionsSubwindows->GetCurrentPage(); // 0x00593760
                RedirectOnProcessFrameTo(page); // 0x0042b3e3
            }
            Timestamp = g_pDisplay->GameTimeMs;
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in OnProcess_2a2::g_0x00573490())
}
