#include "CXPoint.h"
#include "CXWndManager.h"
#include "CXWnd.h"
#include "CTextureAnimation.h"
#include "CXWndDrawTemplate.h"
// 0x005727b0 CXWnd::DrawMinimizeBox -- Mac DrawMinimizeBox() const: the minimize box (draw template +0x1bc, piece 3), pressed,
// flyby or normal as the mouse has it. Was the stand-in CXWnd_dtb::g_0x005727b0.
#pragma optimize("t", on)



extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer


int CXWnd::DrawMinimizeBox() const   // 0x005727b0
{
    CTextureAnimation* anim;

    if (DrawTemplate != 0) {
        CXRect rect = GetHitTestRect(3);
        char isDown = (*g_ppCXWndManager)->IsWindowPieceDown((CXWnd*)(this), 3); // 0x00809c34; 0x0059fb10

        CXPoint pt = (*g_ppCXWndManager)->AbsMouse;   // 0x00809c34
        char inRect;
        if (pt.x < rect.left || pt.x >= rect.right || pt.y < rect.top || pt.y >= rect.bottom)
            inRect = 0;
        else
            inRect = 1;

        CButtonDrawTemplate* t = &DrawTemplate->MinimizeBox;
        if (isDown) {
            if (inRect && (anim = t->PressedFlyby) != 0) goto have;
            anim = t->Pressed;
            if (anim) goto have;
        }
        else if (inRect) {
            anim = t->Flyby;
            if (anim) goto have;
        }
        anim = t->Normal;
        if (anim != 0) {
have:
            return anim->Draw(rect, GetScreenRect(), -1, 0xff000000); // 0x005751c0
        }
    }
    return 0;
}
#pragma optimize("", on)
