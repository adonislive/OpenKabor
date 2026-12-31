#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
#include "CTextureFont.h"
// 0x00574800 CXWnd::DrawTooltipAtPoint (Zeal's BasicWnd::DrawTooltipAtPoint, MMOBUGS, Mac DrawTooltipAtPoint(CXPoint) const): the
// tooltip text in a 0xc8000080 box at pt (GetTooltipRect 0x005746f0 at the mouse, else 0x00574750), when there is text and a font
#include "Interlocked.h"

#pragma optimize("t", on)
#pragma optimize("y", off)


#include "CXRect.h"
#include "CXPoint.h"



#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
#include "CXSize.h"

#include "CXWnd.h"

void CXWnd::DrawTooltipAtPoint(CXPoint pt) const {   // 0x00574800
    CXStr text;
    text = this->GetTooltip();
    if (text.rep && *(int*)(text.rep + 8) != 0 && this->FontPointer != 0) {
        int w = this->FontPointer->GetTextExtent(text) + 4; // 0x005a48b0
        int h = this->FontPointer->GetHeight() + 2;
        CXRect* r;
        int x0, y0, x1;
        CXRect rect;
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        int mx = mgr->AbsMouse.x;
        int my = mgr->AbsMouse.y;
        if (pt.x == mx && pt.y == my) {
            r = &GetTooltipRect(CXSize(w, h));   // 0x005746f0
            x0 = r->left; y0 = r->top; x1 = r->right; rect.bottom = r->bottom;
        } else {
            r = &GetTooltipRect(pt, CXSize(w, h));   // 0x00574750
            x0 = r->left; y0 = r->top; x1 = r->right; rect.bottom = r->bottom;
        }
        rect.left = x0; rect.top = y0; rect.right = x1;
        CXWnd::DrawColoredRect(rect, 0xc8000080, rect); // 0x00574380
        this->FontPointer->DrawWrappedText(text, *(CXRect*)&rect, *(CXRect*)&rect, 0xffffffff, 0x31, 0);   // 0x005a4a30
    }
}
