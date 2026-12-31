#include "CEditBaseWnd.h"

// 0x005c49a0 CIMEComposition::addCompositionHighlights() (MMOBUGS EQClasses.h:2341; our earlier name: updateSelectionFromIME):
// selects the composed range SelStart..SelEnd in the edit window (CEditBaseWnd::SetSel 0x005a74f0) when both are set; returns 1 with no
// window, else 0
#pragma optimize("t", on)
#include "CIMEComposition.h"
#include "CEditWnd.h"
int CIMEComposition::addCompositionHighlights()   // 0x005c49a0
{
    CEditWnd* wnd = EditWnd;
    if (!wnd) return 1;
    int start = SelStart;
    if (start == -1) return 0;
    int end = SelEnd;
    if (end == -1) return 0;
    wnd->SetSel(start, end); // 0x005a74f0
    return 0;
}
#pragma optimize("s", on)
