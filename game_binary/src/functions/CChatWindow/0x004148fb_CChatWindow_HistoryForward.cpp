#include "CChatWindow.h"
#include "CEditWnd.h"
// 0x004148fb CChatWindow_HistoryForward
// Mac's, PPC's and MMOBUGS's list's name (__ZN11CChatWindow14HistoryForwardEv, HistoryForward__11CChatWindowFv,
// EQClasses.h:1155); ours: HandleKeyboardInput. It steps one line forward in the input history: at the newest it
// empties the input box, else it puts the next line there. Callers: WndNotification 0x00413be9 (the input box's
// down key, 0xd0) and ExecuteCmd 0x0054050c.
// Scroll-down twin of 0x0041487d HistoryBack.
// Adds: scrollIdx==currentIdx early-clear, idx==currentIdx clear, else history copy.
// Empty-string ctor CXStr(int*) -> CALL 0x00575f30 (per Clear 0x00414c1e pattern).
#include "Interlocked.h"

extern "C" int g_0x0062ffe0;

#include "CXStr.h"

struct CXStrData_csu {
    int field_0, field_4, length;
};



void CChatWindow::HistoryForward()   // 0x004148fb
{
    if (ScrollIdx == CurrentIdx) {
        if (CWChatInput != 0) {
            CWChatInput->SetWindowTextA(CXStr((const char*)(&g_0x0062ffe0)));
        }
        return;
    }

    int idx = ScrollIdx + 1;
    if (idx >= 0x28) idx = 0;

    if (idx == CurrentIdx) {
        if (CWChatInput != 0) {
            CWChatInput->SetWindowTextA(CXStr((const char*)(&g_0x0062ffe0)));
        }
        ScrollIdx = idx;
    } else {
        int rep = History[idx].rep;
        int length;
        if (rep != 0) {
            length = ((CXStrData_csu*)rep)->length;
        } else {
            length = 0;
        }
        if (length <= 0) return;
        if (CWChatInput != 0) {
            CWChatInput->SetWindowTextA(History[idx]);
        }
        ScrollIdx = idx;
    }
}
