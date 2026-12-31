#include "CXStr.h"

// 0x0041487d CChatWindow_HistoryBack
// Mac's, PPC's and MMOBUGS's list's name (__ZN11CChatWindow11HistoryBackEv, HistoryBack__11CChatWindowFv,
// EQClasses.h:1154); ours: ScrollChatHistoryUp. It steps one line back in the 40-line input history (wrapping, and
// stopping at CurrentIdx) and, if that line isn't empty, puts it in the input box. Callers: WndNotification
// 0x00413be9 (the input box's up key, 0xc8) and ExecuteCmd 0x0054050c.
// Apply f131 pattern: inline two-load copy ctor + ~T() declaration
#include "Interlocked.h"

struct CXStrData_csu {
    int field_0, field_4, length;
};



#include "CChatWindow.h"
#include "CEditWnd.h"
void CChatWindow::HistoryBack()   // 0x0041487d
{
    int idx = ScrollIdx - 1;
    if (idx < 0) idx = 0x27;
    if (idx == CurrentIdx) return;

    int rep = History[idx].rep;
    int length;
    if (rep != 0) {
        length = ((CXStrData_csu*)rep)->length;
    } else {
        length = 0;
    }

    if (length > 0) {
        if (CWChatInput != 0) {
            CWChatInput->SetWindowTextA(History[idx]);
        }
        ScrollIdx = idx;
    }
}
