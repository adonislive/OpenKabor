// 0x005a44a0 CEditWnd::EnsureCaretVisible (Mac, MMOBUGS): for an editable multi-line window, scrolls so that the caret's line is in the client rect
#include "CEditWnd.h"
#include "CTextureFont.h"
#include "CXPoint.h"

#pragma optimize("t", on)
void CEditWnd::EnsureCaretVisible()   // 0x005a44a0
{
    if (!((unsigned char)((unsigned)WindowStyleFlags >> 16) & 1))
        return;
    if (!Editable)
        return;
    int fontHeight = FontPointer->GetHeight();
    CalculateScrollRange(); // 0x005a4230
    CXRect rect = GetClientRect();   // slot 54
    CXPoint pt = SelRevFlag ? PointFromPrintableChar(Caret_End) : PointFromPrintableChar(Caret_Start);   // slot 66
    if (pt.y < rect.top) {
        VScrollPos += pt.y - rect.top;
    }
    if (pt.y + fontHeight > rect.bottom) {
        VScrollPos += pt.y - rect.bottom + fontHeight;
    }
}
#pragma optimize("", on)
