extern unsigned long g_0x00809fd4;   // 0x00809fd4; the tick of the last frame (Mac's static uLastTimeHere in CXWndManager::ProcessFrame 0x005a07d0)
#include "CIMEManager.h"
// 0x005a07d0 CXWndManager::ProcessFrame (Mac, MMOBUGS EQClasses.h:5108 int ProcessFrame(); our earlier name: ProcessWindowTransitions): the
// per-frame update: keeps the tick; repeats a held scroll button (modes 0xA-0x10, while the mouse is on it) and a held key (mode 0x14,
// every 50 ms after 250 ms); runs every window's ProcessTransition 0x00573780 and OnProcessFrame (CXWnd's 0x00573490); then deletes
// a window marked for it (CleanupWindows 0x005a0c70)
#include "CXWnd.h"
#include "CXPoint.h"

#include "CXWndManager.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);   // 0x005e3118 GetTickCount

#pragma optimize("t", on)
int CXWndManager::ProcessFrame()   // 0x005a07d0
{
    int result = 0;

    if (CursorMode == 0) {
        g_0x00809fd4 = GetTickCount(); // 0x005e3118
    } else {
        g_0x00809fd4 = GetTickCount(); // 0x005e3118

        if (CursorMode == 0xa) {
            if (ActiveWnd) {
                int code = 0x1d;
                ActiveWnd->HitTest(AbsMouse, &code);
                if (code == 0x7)
                    ActiveWnd->OnVScroll(1, 0);
            }
        }
        if (CursorMode == 0xd) {
            if (ActiveWnd) {
                int code = 0x1d;
                ActiveWnd->HitTest(AbsMouse, &code);
                if (code == 0x8)
                    ActiveWnd->OnVScroll(3, 0);
            }
        }
        if (CursorMode == 0xf) {
            if (ActiveWnd) {
                int code = 0x1d;
                ActiveWnd->HitTest(AbsMouse, &code);
                if (code == 0xc)
                    ActiveWnd->OnHScroll(1, 0);
            }
        }
        if (CursorMode == 0x10) {
            if (ActiveWnd) {
                int code = 0x1d;
                ActiveWnd->HitTest(AbsMouse, &code);
                if (code == 0xd)
                    ActiveWnd->OnHScroll(3, 0);
            }
        }
        if (CursorMode == 0xb) {
            if (ActiveWnd) {
                int code = 0x1d;
                ActiveWnd->HitTest(AbsMouse, &code);
                if (code == 0xa)
                    ActiveWnd->OnVScroll(5, 0);
            }
        }
        if (CursorMode == 0xc) {
            if (ActiveWnd) {
                int code = 0x1d;
                ActiveWnd->HitTest(AbsMouse, &code);
                if (code == 0xb)
                    ActiveWnd->OnVScroll(6, 0);
            }
        }
    }

    if (CursorMode == 0x14) {
        if (FocusWnd) {
            if (!(g_pImeManager && !g_pImeManager->imeIsOff())) { // 0x00809dc0; 0x005a8b70
                unsigned int elapsed = GetTickCount() - LastKeyTime; // 0x005e3118
                if (elapsed > 0xfa) {
                    int n = (elapsed - 0xfa) / 50;
                    int j = 0;
                    while (n > KeyRepeatCount) {
                        if (j >= 0xa)
                            break;
                        FocusWnd->HandleKeyboardMsg(LastKeyCode, GetKeyboardFlags(), true);   // 0x0059e6f0
                        KeyRepeatCount++;
                        j++;
                    }
                }
            }
        }
    }

    for (int i = 0; i < Windows.count; i++) {
        result = Windows[i]->ProcessTransition();
        if (result < 0)
            break;
        if (!Windows[i]->IsReallyVisible()) // 0x00573c30
            Windows[i]->SetMouseOver(0); // 0x005756d0
        result = Windows[i]->OnProcessFrame();
        if (result < 0)
            break;
    }

    Unknown059 = 0;
    CleanupWindows();   // 0x005a0c70
    return result;
}
#pragma optimize("", on)
