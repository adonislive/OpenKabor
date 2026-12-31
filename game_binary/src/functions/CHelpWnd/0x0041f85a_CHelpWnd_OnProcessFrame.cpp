#include "CDisplay.h"
#include "CXWnd.h"
#include "CStmlWnd.h"
#include "CHelpWnd.h"   // the real class (includes CXWnd.h)
// 0x0041f85a CHelpWnd_OnProcessFrame



int CHelpWnd::OnProcessFrame()   // 0x0041f85a
{
    int now = g_pDisplay->GameTimeMs;
    if (now - (int)LastUpdateTime > 250) {
        if (BackButton != 0 && Display != 0) {
            int b = (Display->*(int (CStmlWnd::*)())&CStmlWnd::CanGoBackward)();   // 0x00589100 (definer returns bool; the caller uses an int)
            BackButton->IsEnabled = (unsigned char)b;
        }
        LastUpdateTime = now;
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CXWnd_sw::g_0x00573490())
}
