#include "COptionsWnd.h"
// 0x0042babf COptionsWnd_DisplayPageOnProcessFrame (228B, large)
// thiscall: sync display page, check global alpha/fade every 10 frames
// 0x0042babf COptionsWnd_DisplayPageOnProcessFrame
#include "CXWndManager.h"
int COptionsWnd::DisplayPageOnProcessFrame()   // 0x0042babf
{
    int val;
    int* p;
    SyncDisplayPage();
    FrameCount++;
    if (FrameCount < 10)
        goto done;
    p = &GlobalAlpha;
    if (g_pCXWndManager->GetGlobalAlpha() != *p) {   // 0x00809db4; 0x005a1270
        val = g_pCXWndManager->GetGlobalAlpha();   // 0x00809db4; 0x005a1270
        *p = val;
        SetBagOptions(val, 2); // 0x0042ca66
    }
    p = &GlobalFadeToAlpha;
    if (g_pCXWndManager->GetGlobalFadeToAlpha() != *p) {   // 0x00809db4; 0x005a1370
        val = g_pCXWndManager->GetGlobalFadeToAlpha();   // 0x00809db4; 0x005a1370
        *p = val;
        SetBagOptions(val, 3); // 0x0042ca66
    }
    p = &GlobalFadeDelay;
    if (g_pCXWndManager->GetGlobalFadeDelay() != *p) {   // 0x00809db4; 0x005a11b0
        val = g_pCXWndManager->GetGlobalFadeDelay();   // 0x00809db4; 0x005a11b0
        *p = val;
        SetBagOptions(val, 0); // 0x0042ca66
    }
    p = &GlobalFadeDuration;
    if (g_pCXWndManager->GetGlobalFadeDuration() != *p) {   // 0x00809db4; 0x005a10f0
        val = g_pCXWndManager->GetGlobalFadeDuration();   // 0x00809db4; 0x005a10f0
        *p = val;
        SetBagOptions(val, 1); // 0x0042ca66
    }
    FrameCount = 0;
done:
    return 0;
}
