#include "CXWnd.h"
#include "CEditWnd.h"
#include "CXPoint.h"   // SelectableCharFromPoint 0x005a2660's point, passed by value
// 0x005a3660 CEditWnd::HandleLButtonDown (Mac, MMOBUGS): when editable, takes the focus and puts the caret at the clicked character,
// extending the selection with flag 1

#pragma optimize("t", on)

// (local struct CXRect: now CXRect.h)




int CEditWnd::HandleLButtonDown(int x, int y, unsigned int flags)   // 0x005a3660
{
    if (!Editable) return 0;

    ((CXWnd*)(this))->SetFocus(); // 0x00572290
    int charIndex = SelectableCharFromPoint(*(CXPoint*)&x);   // 0x005a2660; x, y: the point eqgame passes (CXWnd's slot keeps two ints, CXWnd.h:98)
    if (charIndex >= 0) {
        if (flags & 1) {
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
        } else {
            Caret_Start = charIndex;
            Caret_End = charIndex;
        }

        CXRect rect = GetClientRect();

        if (x <= rect.left) {
            MouseInsideFlag = 0;
            EnsureCaretVisible(); // 0x005a44a0
            goto done;
        }
        MouseInsideFlag = 1;
    }
    EnsureCaretVisible(); // 0x005a44a0
done:
    return 0;
}
