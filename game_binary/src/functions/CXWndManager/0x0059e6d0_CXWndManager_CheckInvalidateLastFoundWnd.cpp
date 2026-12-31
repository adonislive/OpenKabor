extern int g_0x00809dc8; // 0x00809dc8; g_nLastFoundHTCode (CXWndManager.h), the hit type FindWnd 0x005a0530 caches with its last window
extern int g_FindWndLastPointX; // 0x00809dd0; the x of the last point FindWnd 0x005a0530 searched (its cache)
extern int g_FindWndLastPointY; // 0x00809dd4; the y of the last point FindWnd 0x005a0530 searched (its cache)
#include "EQMisc.h"

// 0x0059e6d0 CXWndManager::CheckInvalidateLastFoundWnd (Mac, MMOBUGS EQClasses.h:5123 void CheckInvalidateLastFoundWnd(); our earlier name:
// ResetMouseState): invalidates FindWnd 0x005a0530's cache: no hover window, a last point no mouse position has, hit type 0
#pragma optimize("t", on)
#include "CXWndManager.h"
class CXWnd; extern "C" CXWnd* g_0x00809dd8;   // mouse_hover_window
void CXWndManager::CheckInvalidateLastFoundWnd() {   // 0x0059e6d0 (`this` unused; callers call it as a member)
    int zero = 0;
    int val = (int)0xFFF0BDC0;
    mouse_hover_window = (CXWnd*)zero;   // 0x00809dd8
    g_FindWndLastPointX = val;   // 0x00809dd0
    g_FindWndLastPointY = val;   // 0x00809dd4
    g_nLastFoundHTCode = zero;   // 0x00809dc8
}
#pragma optimize("", on)

