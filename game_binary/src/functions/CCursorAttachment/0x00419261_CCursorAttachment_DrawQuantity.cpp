#include "CXWnd.h"
#include "CCursorAttachment.h"
#include "CTextureFont.h"
// 0x00419261 CCursorAttachment_DrawQuantity
// Mac (__ZNK17CCursorAttachment12DrawQuantityEv), PPC (DrawQuantity__17CCursorAttachmentCFv) and MMOBUGS's list
// (EQClasses.h:1415); ours: DrawCursorAttachmentText. While active, with Quantity 1 or more, it draws Quantity with
// QuantityFont on a dark box. Caller: Draw 0x00419163.
// Twins: CComboWnd::Draw 0x005a1ad0 (DrawWrappedText 0x005a4a30 + DrawColoredRect 0x00574380 by value),
//        UIElement_setUIPropertyIntValue (CXStr(int,len,pad) temporary),
//        CXWnd_DrawColoredRect (CXRect rect, color, CXRect clip)
#include "Interlocked.h"

// (local struct CXRect: now CXRect.h)

#include "CXStr.h"




void CCursorAttachment::DrawQuantity()   // 0x00419261
{
    if (Quantity >= 1 && Activated != 0) {
        CXRect rect = GetClientRect();
        CXRect clip = ((CXWnd*)(this))->GetClientClipRect(); // 0x00574c10
        if (AttachType == 2 || AttachType == 8) {
            rect.bottom -= 6;
            rect.right -= 6;
            rect.top = rect.bottom - 10;
            rect.left = rect.right - 12;
            CXWnd::DrawColoredRect(rect, 0xff404040, rect); // 0x00574380
            QuantityFont->DrawWrappedText(CXStr(Quantity, 2, 0x20), rect, clip, -1, 0, 0);   // 0x005a4a30
        } else {
            rect.top = rect.bottom - 4;
            rect.bottom = QuantityFont->GetHeight() + rect.top;
            CXWnd::DrawColoredRect(rect, 0xff404040, rect); // 0x00574380
            QuantityFont->DrawWrappedText(CXStr(Quantity, 2, 0x20), rect, rect, -1, 0x11, 0);   // 0x005a4a30
        }
    }
}
