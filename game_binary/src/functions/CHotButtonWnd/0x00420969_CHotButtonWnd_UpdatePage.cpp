extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4
#include "CHotButtonWnd.h"
#include "EQMisc.h"   // g_HotkeyPage
#include "CLabel.h"

// 0x00420969 CHotButtonWnd_UpdatePage
// Mac (__ZN13CHotButtonWnd10UpdatePageEv), PPC (UpdatePage__13CHotButtonWndFv) and MMOBUGS's list (EQClasses.h:2305); ours:
// Activate_HotkeyPage. It wraps the hotkey page (g_HotkeyPage) to 0-9 and writes page + 1 to the page label. Callers:
// Activate 0x0041fac6, WndNotification 0x00420462, ExecuteCmd 0x0054050c.
// attempt 6: single 3-param ctor with defaults (like original CXStr)

extern "C" {
}

#include "CXStr.h"



void CHotButtonWnd::UpdatePage()   // 0x00420969
{
    signed char page = g_HotkeyPage;   // 0x007f69f6
    if (page < 0) {
        page = 9;
        g_HotkeyPage = page;   // 0x007f69f6
    }
    if (page >= 10) {
        page = 0;
        // Left by address on purpose: this store is g_HotkeyPage (0x007f69f6) in the one form this function forces to
        // memory, which the project's guardrail does not let us rewrite, so it keeps its address spelling.
        *(volatile signed char*)((unsigned char*)((unsigned char*)&g_0x007f69f4 + 0x2)) = page;   // 0x007f69f6
    }
    PageIndex = (int)page;
    if (CurrentPageLabel) {
        CurrentPageLabel->SetWindowTextA(CXStr(PageIndex + 1, 2, 0x20));
    }
}
