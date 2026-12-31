
// 0x005c4480 CIMEComposition::getCompositionArea() const (MMOBUGS EQClasses.h:2334; our earlier stand-in:
// stub_gwsr::GetWindowScreenRect()): the edit window's screen rect (CXWnd::GetScreenRect 0x005751c0), or (-1, -1, -1, -1) with no
// window
// Source shape: four int locals (-1 each), filled from the window's screen rect, then the result made from them.

#include "CXWnd.h"
#include "CEditWnd.h"
#include "CIMEComposition.h"



#pragma optimize("t", on)
CXRect CIMEComposition::getCompositionArea() const   // 0x005c4480
{
    int left = -1, top = -1, right = -1, bottom = -1;
    if (EditWnd) {
        // Left on purpose (measured): the returned rect read through its address; held in a CXRect local the
        // function keeps its size (0x50) but its bytes differ.
        const CXRect* r = &EditWnd->GetScreenRect(); // 0x005751c0
        left = r->left;
        top = r->top;
        right = r->right;
        bottom = r->bottom;
    }
    CXRect result(left, top, right, bottom);
    return result;
}
#pragma optimize("", on)
