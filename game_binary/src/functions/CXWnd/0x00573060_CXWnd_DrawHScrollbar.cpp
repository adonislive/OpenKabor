// 0x00573060 CXWnd::DrawHScrollbar (Mac DrawHScrollbar(int, int, int) const): the horizontal scrollbar -- its two buttons
// (piece 0xc at the left, 0xd at the right) disabled, pressed, flyby or normal, the track between them, and the thumb (piece 0xe)
// while HScrollMax > 0; -1 if a draw fails
#pragma optimize("t", on)

#include "CXWnd.h"
#include "CXWndDrawTemplate.h"
#include "CTextureAnimation.h"

struct CXRect_and {   // definer's declaration (0x00437651_CXRect_operator_and.cpp; its fields)
    int Left;
    int Top;
    int Right;
    int Bottom;
    CXRect_and Intersect(CXRect_and other) const;   // 0x00437651
};






#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
void __cdecl TRACE_MESSAGE(const char*, ...);   // 0x005a8e00


int CXWnd::DrawHScrollbar(int scrollMax, int scrollPos, int pressedPiece) const   // DrawNC passes the scroll range and position
{
    CXWndDrawTemplate* pP = DrawTemplate;
    int result = 0;
    int ret = -1;

    if (pP == 0)
        return 0;

    CXRect innerRect = GetInnerRect();

    CXRect bounds;
    bounds.bottom = 0; bounds.right = 0; bounds.top = 0; bounds.left = 0;

    CXWndManager* pMgr = *g_ppCXWndManager;   // 0x00809c34
    CXPoint mousePos = pMgr->AbsMouse;
    int mouseX = mousePos.x;
    int mouseY = mousePos.y;
    char disabled = (HScrollMax == 0);

    // the left button (piece 0xc, the template's UpButton)
    { CXRect hitOut; CXRect* p = &GetHitTestRect(0xc);
      bounds.left = p->left; bounds.top = p->top; bounds.right = p->right; bounds.bottom = p->bottom; }
    char inRect;
    if (mouseX < bounds.left || mouseX >= bounds.right || mouseY < bounds.top || mouseY >= bounds.bottom)
        inRect = 0;
    else
        inRect = 1;

    CButtonDrawTemplate* t2;
    unsigned int bg;
    CTextureAnimation* anim;
    CButtonDrawTemplate* t = &DrawTemplate->HScrollbar.UpButton;
    if (disabled) {
        if (t->Disabled) anim = t->Disabled;
        else anim = t->Normal;
    } else if (pressedPiece == 0xc) {
        if (inRect && t->PressedFlyby) anim = t->PressedFlyby;
        else if (t->Pressed) anim = t->Pressed;
        else anim = t->Normal;
    } else if (inRect && t->Flyby) {
        anim = t->Flyby;
    } else {
        anim = t->Normal;
    }
    if (anim != 0) {
        result = anim->Draw(bounds, innerRect, -1, 0xff000000);   // 0x00596140
        if (result < 0) {
            TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x414);   // 0x005a8e00; 0x0062a790; 0x0062a868
            goto done;
        }
    }

    // the right button (piece 0xd, DownButton)
    { CXRect hitOut; CXRect* p = &GetHitTestRect(0xd);
      bounds.left = p->left; bounds.top = p->top; bounds.right = p->right; bounds.bottom = p->bottom; }
    char inRect2;
    if (mouseX < bounds.left || mouseX >= bounds.right || mouseY < bounds.top || mouseY >= bounds.bottom)
        inRect2 = 0;
    else
        inRect2 = 1;

    CTextureAnimation* anim2;
    t2 = &DrawTemplate->HScrollbar.DownButton;
    if (disabled) {
        if (t2->Disabled) anim2 = t2->Disabled;
        else anim2 = t2->Normal;
    } else if (pressedPiece == 0xd) {
        if (inRect2 && t2->PressedFlyby) anim2 = t2->PressedFlyby;
        else if (t2->Pressed) anim2 = t2->Pressed;
        else anim2 = t2->Normal;
    } else if (inRect2 && t2->Flyby) {
        anim2 = t2->Flyby;
    } else {
        anim2 = t2->Normal;
    }
    if (anim2 != 0) {
        result = anim2->Draw(bounds, innerRect, -1, 0xff000000);   // 0x00596140
    }
    if (result < 0) {
        TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x41f);   // 0x005a8e00; 0x0062a790; 0x0062a868
        goto done;
    }

    // the track between them (Middle, tinted MiddleTint), inside the inner rect
    { CXRect hitOut; CXRect* p = &GetHitTestRect(0xc);
      bounds.left = p->left; bounds.top = p->top; bounds.right = p->right; bounds.bottom = p->bottom; }
    bounds.left = bounds.right;
    { CXRect hitOut; bounds.right = GetHitTestRect(0xd).left; }
    result = (DrawTemplate->HScrollbar.Middle.*(int (CUITextureInfo::*)(CXRect_and, unsigned int, unsigned int))(int (CUITextureInfo::*)(CXRect, unsigned long, unsigned long) const)&CUITextureInfo::Tile)(((const CXRect_and*)&bounds)->Intersect(*(CXRect_and*)&innerRect), DrawTemplate->HScrollbar.MiddleTint, 0xff000000);   // 0x005a9170 (the colour overload picked, then re-typed: the rect argument takes the CXRect_and result), 0x00437651
    if (result < 0) {
        TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x426);   // 0x005a8e00; 0x0062a790; 0x0062a868
        goto done;
    }

    // the thumb (piece 0xe), while HScrollMax > 0
    if (HScrollMax > 0) {
        { CXRect hitOut; CXRect* p = &GetHitTestRect(0xe);
          bounds.left = p->left; bounds.top = p->top; bounds.right = p->right; bounds.bottom = p->bottom; }
        if (DrawTemplate->HScrollbar.Thumb.Draw(bounds, innerRect) < 0) {   // 0x005a4ec0
            TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x42d);   // 0x005a8e00; 0x0062a790; 0x0062a868
            goto done;
        }
    }

    ret = 0;
done:
    return ret;
}
#pragma optimize("", on)
