#include "CXWndDrawTemplate.h"
#include "CXRect.h"
#include "CTextureFont.h"
// 0x005729b0 CXWnd::DrawTitleBar (Mac DrawTitleBar(CXRect) const): the title bar's frame and icon, the minimize, tile and close
// boxes the style asks for, and the window text; -1 if one fails
extern "C" char g_0x0062ffe0[];
void __cdecl TRACE_MESSAGE(const char*, ...);   // 0x005a8e00


#include "CXWnd.h"

#include "CXStr.h"
#pragma optimize("t", on)

#include "CTAFrameDraw.h"
#include "CTextureAnimation.h"



struct CXRect_raw {   // a rect filled in place or field by field (not zero-built)
    int left, top, right, bottom;
    operator CXRect&() { return *(CXRect*)this; }
};
// 0x005729b0
int CXWnd::DrawTitleBar(CXRect arg) const   // 0x005729b0 (virtual slot 11, callgraph DrawWindowAndContents)
{
    unsigned int color = 0xffc0c0c0;
    if (IsActive()) color = 0xffffffff; // 0x00574e40

    CXRect_raw hit;
    // Left on purpose (measured): GetHitTestRect(6) (vtable slot 52, +0xD0) is called with this function's own rect (hit
    // here, th below) as its hidden result pointer and the result read through the returned pointer, as eqgame does, so the
    // member-pointer call reads the slot. Written `CXRect* r = &GetHitTestRect(6);` (both sites) the results land in compiler
    // temporaries instead (640 -> 624 B).
    CXRect* r = (this->*(*(CXRect* (CXWnd::**)(CXRect*, int) const)(*(char**)this + 0xd0)))((CXRect*)&hit, 6);   // slot 52
    int left = r->left;
    int top = r->top;
    int right = r->right;
    int bottom = r->bottom;
    hit.bottom = bottom;

    if (DrawTemplate != 0) {
        CXRect_raw rr;
        rr.left = left; rr.top = top; rr.right = right; rr.bottom = bottom;
        if (DrawTemplate->Titlebar.Draw(rr, rr) < 0) {   // 0x005a4ec0
            TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\XWnd.cpp", 0x380);   // 0x005a8e00; 0x0062a790; 0x0062a868
            return -1;
        }
    }

    if (TitlebarIcon != 0) {
        int bottomY = bottom - top + left;
        CXRect_raw scrBuf;
        CXRect sr = *(this->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)&scrBuf);   // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
        CXRect clip(-1, -1, -1, -1);
        if (bottomY >= sr.left) {
            if (left > sr.right || top > sr.bottom) {
                ;
            } else if (hit.bottom < sr.top) {
                ;
            } else {
                clip.left = left;
                if (left <= sr.left) clip.left = sr.left;
                clip.top = top;
                if (top <= sr.top) clip.top = sr.top;
                clip.right = sr.right;
                if (bottomY < sr.right) clip.right = bottomY;
                clip.bottom = hit.bottom;
                if (hit.bottom >= sr.bottom) clip.bottom = sr.bottom;
            }
        }
        TitlebarIcon->Draw(CXPoint(left, top), clip, color, 0xff000000);   // 0x00596270
    }

    if ((WindowStyleFlags & 0x20) && DrawMinimizeBox() < 0) { // 0x005727b0
        TRACE_MESSAGE("DrawMinimizeBox Failed\n");   // 0x005a8e00; 0x0062a8ac
        return -1;
    }
    if (((WindowStyleFlags & 0x10) == 0 || DrawTileBox() >= 0) && // 0x005728b0
        ((WindowStyleFlags & 0x08) == 0 || DrawCloseBox() >= 0)) { // 0x005726b0
        if (FontPointer != 0) {
            CXRect_raw th;
            CXRect* tr = (this->*(*(CXRect* (CXWnd::**)(CXRect*, int) const)(*(char**)this + 0xd0)))((CXRect*)&th, 6);   // slot 52; left on purpose, the reason is above the first call
            int tleft = tr->left;
            int ttop = tr->top;
            arg.right = tr->right;
            int tbottom = tr->bottom;
            int textTop = (tbottom - ttop - FontPointer->GetHeight()) / 2 - 1 + ttop;
            CXRect_raw rect;
            rect.left = tleft; rect.top = textTop; rect.right = arg.right; rect.bottom = tbottom;
            FontPointer->DrawWrappedText(*(CXStr*)&Text, *(CXRect*)&rect, *(CXRect*)&rect, color, 0x11, 0);   // 0x005a4a30
        }
        return 0;
    }
    TRACE_MESSAGE("CUITextureInfo::Draw Failed\n");   // 0x005a8e00; 0x0062a88c
    return -1;
}
#pragma optimize("", on)
