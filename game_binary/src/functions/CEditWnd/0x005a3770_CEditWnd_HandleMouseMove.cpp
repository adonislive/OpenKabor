#include "CEditWnd.h"
// 0x005a3770 CEditWnd::HandleMouseMove (Mac, MMOBUGS; our earlier name: HandleLButtonHeld)
// Only acts when this is the currently mouse-held window.

#pragma optimize("t", on)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer






int CEditWnd::HandleMouseMove(int x, int y, unsigned int unused)   // 0x005a3770
{
    if (!Editable) return 0;
    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    if (mgr->ActiveWnd != this) return 0;

    int charIndex = SelectableCharFromPoint(*(CXPoint*)&x);   // 0x005a2660; x, y: the point eqgame passes (CXWnd's slot keeps two ints, CXWnd.h:98)
    int caret;
    if (SelRevFlag != 0) {
        caret = Caret_Start;
    } else {
        caret = Caret_End;
    }
    if (charIndex > caret) {
        SelRevFlag = 1;
        Caret_Start = caret;
        Caret_End = charIndex;
    } else {
        SelRevFlag = 0;
        Caret_Start = charIndex;
        Caret_End = caret;
    }

    CXRect rect = GetClientRect();

    if (x <= rect.left) {
        MouseInsideFlag = 0;
        EnsureCaretVisible(); // 0x005a44a0
        goto done;
    }
    MouseInsideFlag = 1;
    EnsureCaretVisible(); // 0x005a44a0
done:
    return 0;
}
