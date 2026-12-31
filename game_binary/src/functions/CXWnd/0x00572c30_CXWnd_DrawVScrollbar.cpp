// 0x00572c30 CXWnd::DrawVScrollbar (Mac DrawVScrollbar(int, int, int) const): the vertical scrollbar -- the up and down buttons
// (pieces 7, 8) disabled, pressed, flyby or normal, the track between them, and the thumb (piece 9) while VScrollMax > 0; -1 if
// a draw fails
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


int CXWnd::DrawVScrollbar(int scrollMax, int scrollPos, int downPiece) const   // DrawNC passes the scroll range and position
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
    char disabled = (VScrollMax == 0);

    // the up button (piece 7)
    { CXRect hitOut; CXRect* p = &GetHitTestRect(7);
      bounds.left = p->left; bounds.top = p->top; bounds.right = p->right; bounds.bottom = p->bottom; }
    char inRect;
    if (mouseX < bounds.left || mouseX >= bounds.right || mouseY < bounds.top || mouseY >= bounds.bottom)
        inRect = 0;
    else
        inRect = 1;

    CButtonDrawTemplate* t2;
    unsigned int bg;
    CTextureAnimation* anim;
    CButtonDrawTemplate* t = &DrawTemplate->VScrollbar.UpButton;
    if (disabled) {
        if (t->Disabled) anim = t->Disabled;
        else anim = t->Normal;
    } else if (downPiece == 7) {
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
            TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x3d6);   // 0x005a8e00; 0x0062a790; 0x0062a868
            goto done;
        }
    }

    // the down button (piece 8)
    { CXRect hitOut; CXRect* p = &GetHitTestRect(8);
      bounds.left = p->left; bounds.top = p->top; bounds.right = p->right; bounds.bottom = p->bottom; }
    char inRect2;
    if (mouseX < bounds.left || mouseX >= bounds.right || mouseY < bounds.top || mouseY >= bounds.bottom)
        inRect2 = 0;
    else
        inRect2 = 1;

    CTextureAnimation* anim2;
    t2 = &DrawTemplate->VScrollbar.DownButton;
    if (disabled) {
        if (t2->Disabled) anim2 = t2->Disabled;
        else anim2 = t2->Normal;
    } else if (downPiece == 8) {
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
        TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x3e1);   // 0x005a8e00; 0x0062a790; 0x0062a868
        goto done;
    }

    // the track between them (Middle, tinted MiddleTint), inside the inner rect
    { CXRect hitOut; CXRect* p = &GetHitTestRect(7);
      bounds.left = p->left; bounds.top = p->top; bounds.right = p->right; bounds.bottom = p->bottom; }
    bounds.top = bounds.bottom;
    { CXRect hitOut; bounds.bottom = GetHitTestRect(8).top; }
    result = (DrawTemplate->VScrollbar.Middle.*(int (CUITextureInfo::*)(CXRect_and, unsigned int, unsigned int))(int (CUITextureInfo::*)(CXRect, unsigned long, unsigned long) const)&CUITextureInfo::Tile)(((const CXRect_and*)&bounds)->Intersect(*(CXRect_and*)&innerRect), DrawTemplate->VScrollbar.MiddleTint, 0xff000000);   // 0x005a9170 (the colour overload picked, then re-typed: the rect argument takes the CXRect_and result), 0x00437651
    if (result < 0) {
        TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x3e8);   // 0x005a8e00; 0x0062a790; 0x0062a868
        goto done;
    }

    // the thumb (piece 9), while VScrollMax > 0
    if (VScrollMax > 0) {
        { CXRect hitOut; CXRect* p = &GetHitTestRect(9);
          bounds.left = p->left; bounds.top = p->top; bounds.right = p->right; bounds.bottom = p->bottom; }
        if (DrawTemplate->VScrollbar.Thumb.Draw(bounds, innerRect) < 0) {   // 0x005a4ec0
            TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x3ef);   // 0x005a8e00; 0x0062a790; 0x0062a868
            goto done;
        }
    }

    ret = 0;
done:
    return ret;
}
#pragma optimize("", on)
