#include "CDisplay.h"
#include "CBuffWindow.h"

// 0x00408f9f CBuffWindow_OnProcessFrame


int CBuffWindow::OnProcessFrame()   // 0x00408f9f
{
    if (Activated) {
        unsigned int* p = &NextRefreshTime;
        unsigned int timer = g_pDisplay->GameTimeMs;
        if (timer >= *p) {
            *p = timer + 50;
            RefreshBuffDisplay(); // 0x00409334
        }
        if (Width || Height) {
            RefreshIconArrangement(); // 0x004090e9
        }
    }
    CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in ((CBuffWnd_opf_v*)this)->g_0x00573490())
    return 0;
}
