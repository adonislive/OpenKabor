#include "CBankWnd.h"
#include "EQMisc.h"

// 0x00435f0f IsBankWndActive
// Mac (__Z15IsBankWndActivev) and PPC (IsBankWndActive__Fv); the file was isBankWindowOpen. One of the Suite_EQ
// module's free functions.
extern "C" char __cdecl IsBankWndActive() {   // 0x00435f0f
    CBankWnd* wnd = g_pBankWnd;   // 0x0063d654
    char result = 0;
    if (wnd) {
        result = wnd->Activated;
    }
    return result;
}

// ============================================================
// Batch 7 ? CLEAN globals functions
// ============================================================
