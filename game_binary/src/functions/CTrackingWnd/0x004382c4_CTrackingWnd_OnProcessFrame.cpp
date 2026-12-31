#include "CTrackingWnd.h"

// 0x004382c4 CTrackingWnd_OnProcessFrame

#include "CDisplay.h"

// 0x004382c4
int CTrackingWnd::OnProcessFrame()   // was void stub_0x004382c4::OnProcessFrame() (CTrackingWnd vtable slot 43)
{
    if (Activated) {
        unsigned int* p = &UpdateTime;
        unsigned int t = g_pDisplay->GameTimeMs;
        if (t >= *p) {
            *p = t + 500;
            UpdateTrackingControls(); // 0x0043851b
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in stub_0x004382c4::g_0x00573490())
}
