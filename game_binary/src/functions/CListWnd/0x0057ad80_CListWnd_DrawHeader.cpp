// 0x0057ad80 CListWnd::DrawHeader (MMOBUGS, Mac DrawHeader() const; slot 67): draws the header row. With no columns, the window
// text; else, per column, its animation (the selected one for the sort column, the mouse-over one under the mouse; centred when
// the label is empty) and its label, justified as the column says. Each piece first passes its rect to DrawHeaderBorder 0x005a7400,
// a function that returns 0. Returns 0.
#include "CListWnd.h"
#pragma optimize("t", on)

struct CXRect_ad80 {
    int x1, y1, x2, y2;
    CXRect_ad80 Intersect(CXRect_ad80 other) const;   // 0x00437651; operator&
};


struct CXStrRep {
    int refcount;
    int alloc;
    int len;
};

#include "CXStr.h"

extern "C" int DrawHeaderBorder(CXRect_ad80 a, CXRect_ad80 b);   // 0x005a7400; stub (return 0), 2 rects by value

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CTextureFont.h"

struct HeaderRects_ad80 {
    CXRect_ad80 c1;         // P+0x48
    CXRect_ad80 textRect;   // P+0x58
};

struct CXRect_and {   // definer's declaration (0x00437651_CXRect_operator_and.cpp: ?Intersect@CXRect_and@@QBE?AU1@U1@@Z; its fields)
    int Left;
    int Top;
    int Right;
    int Bottom;
    CXRect_and Intersect(CXRect_and other) const;   // 0x00437651
};
#include "CTextureAnimation.h"
__forceinline CXSize SizeOf(CTextureAnimation* a) { return a->Size; }   // left on purpose: each read is its own copy, as eqgame reads it (measured: reading tex->Size.cx directly changes the code)



struct CRect_0x0057a810 { public: CRect_0x0057a810(int l, int t, int r, int b); };   // definer's constructor (??0CRect_0x0057a810@@QAE@HHHH@Z)
// 0x0057ad80
int CListWnd::DrawHeader() const   // 0x0057ad80
{
    CXRect_ad80 headerRect;
    HeaderRects_ad80 q;
    int color;
    int columnIndex;

    CXRect client = GetClientRect();
    CXRect_ad80& clientRect = *(CXRect_ad80*)&client;
    clientRect.x1++;
    CXRect clipRect = GetClientClipRect();
    (this->*(CXRect* (CListWnd::*)(CXRect*, int) const)&CListWnd::GetHeaderRect)((CXRect*)&headerRect, -1);   // 0x0057cf00 by value, called in its out-pointer form

    q.textRect.y2 = 0;
    q.textRect.x2 = 0;
    q.textRect.y1 = 0;
    q.textRect.x1 = 0;

    if (Columns.count == 0) {
        CXStr title = GetWindowTextA();
        color = HeaderTextColor;
        DrawHeaderBorder(headerRect, *(CXRect_ad80*)&clipRect);   // 0x005a7400

        q.textRect.x1 = headerRect.x1 + 2;
        q.textRect.x2 = headerRect.x2 - 2;
        q.textRect.y1 = headerRect.y1 + 2;
        q.textRect.y2 = headerRect.y2 - 2;

        FontPointer->DrawWrappedText(title, *(CXRect*)&q.textRect,   // 0x005a4a30
            *(CXRect*)&(((const CXRect_and*)&headerRect)->Intersect(*(CXRect_and*)&clientRect).Intersect(*(CXRect_and*)&clipRect)), color, 1, 0);   // 0x00437651 (2; the definer's struct name, direct calls)

        headerRect.x1 = headerRect.x2;
    } else {
        for (columnIndex = 0;
             columnIndex < (Columns.count < 1 ? 1 : Columns.count);
             columnIndex++) {
            int just = 0;
            int j1 = GetColumnJustification(columnIndex);
            if (j1 == 1) {
                just = 0x10;
                headerRect.x2 = GetColumnWidth(columnIndex) + headerRect.x1;
            } else {
                if (GetColumnJustification(columnIndex) == 2) {
                    just = 8;
                }
                headerRect.x2 = GetColumnWidth(columnIndex) + headerRect.x1;
            }
            CXStr headerText = GetColumnLabel(columnIndex);
            color = HeaderTextColor;
            CTextureAnimation* tex = (CTextureAnimation*)GetColumnAnimation(columnIndex);   // 0x00579410; the cast while CTextureAnimation::Draw 0x00596270 is not const

            CTextureAnimation* st;
            if (columnIndex == SortColumn) {
                st = (CTextureAnimation*)GetColumnAnimationSelected(columnIndex);   // 0x00579470; the same cast
            } else {
                CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
                int mx = mgr->AbsMouse.x;
                int my = mgr->AbsMouse.y;
                if (!(mx >= headerRect.x1 && mx < headerRect.x2 &&
                      my >= headerRect.y1 && my < headerRect.y2)) goto skip_tex;
                st = (CTextureAnimation*)GetColumnAnimationMouseOver(columnIndex);   // 0x005794d0; the same cast
            }
            if (st) tex = st;
skip_tex:

            DrawHeaderBorder(headerRect, *(CXRect_ad80*)&clipRect);   // 0x005a7400

            q.textRect.x1 = headerRect.x1 + 2;
            q.textRect.x2 = headerRect.x2 - 2;
            q.textRect.y1 = headerRect.y1 + 2;
            q.textRect.y2 = headerRect.y2 - 2;

            if (tex != 0) {
                CXRect_ad80 c2;
                if (headerText.rep == 0) { if ((q.textRect.x1 ^ (int)tex) != 1) goto center; goto center; }
                if (((CXStrRep*)headerText.rep)->len != 0) goto skip_center;
            center:
                q.textRect.x1 += ((((int*)&clientRect)[10] - SizeOf(tex).cx) - q.textRect.x1) / 2;
            skip_center: ;
                q.c1.x1 = -1; q.c1.y1 = -1; q.c1.x2 = -1; q.c1.y2 = -1;
                if (headerRect.x2 < clientRect.x1) goto blk1_done;
                if (headerRect.x1 > clientRect.x2) goto blk1_done;
                if (headerRect.y1 > clientRect.y2) goto blk1_done;
                if (headerRect.y2 < clientRect.y1) goto blk1_done;
                {
                    if (headerRect.x1 > clientRect.x1) { q.c1.x1 = headerRect.x1; if (q.textRect.x1 != (int)this) goto c1j; goto c1j; } q.c1.x1 = *(const int*)((const char*)&headerRect + 0x28); c1j:   // both arms reach the same label on purpose: the test shapes VC6's block layout to eqgame's (measured: without it the code changes); `this` is only an opaque value here
                    q.c1.y1 = headerRect.y1; if (headerRect.y1 <= clientRect.y1) q.c1.y1 = clientRect.y1;
                    q.c1.x2 = headerRect.x2; if (headerRect.x2 >= clientRect.x2) q.c1.x2 = clientRect.x2;
                    if (headerRect.y2 < clientRect.y2) q.c1.y2 = headerRect.y2; else q.c1.y2 = clientRect.y2;
                }
                blk1_done: ;
                CXRect_ad80 cclip;
                cclip = *(CXRect_ad80*)&clipRect;
                ((CRect_0x0057a810*)(&c2))->CRect_0x0057a810::CRect_0x0057a810(-1, -1, -1, -1);
                if (q.c1.x2 >= cclip.x1 && q.c1.x1 <= cclip.x2 &&
                    q.c1.y1 <= cclip.y2 && q.c1.y2 >= cclip.y1) {
                    c2.x1 = q.c1.x1 > cclip.x1 ? q.c1.x1 : cclip.x1;
                    c2.y1 = q.c1.y1 > cclip.y1 ? q.c1.y1 : cclip.y1;
                    c2.x2 = q.c1.x2 < cclip.x2 ? q.c1.x2 : cclip.x2;
                    c2.y2 = q.c1.y2; if (q.c1.y2 >= cclip.y2) c2.y2 = cclip.y2;
                }

                tex->Draw(CXPoint(q.textRect.x1, q.textRect.y1), *(CXRect*)&c2, -1, 0xff000000);   // 0x00596270 (c2 is this file's own rect type)
                q.textRect.x1 += SizeOf(tex).cx;
            }

            int flags = just | 1;

            FontPointer->DrawWrappedText(headerText, *(CXRect*)&q.textRect,   // 0x005a4a30
                *(CXRect*)&(((const CXRect_and*)&headerRect)->Intersect(*(CXRect_and*)&clientRect).Intersect(*(CXRect_and*)&clipRect)), color, flags, 0);   // 0x00437651 (2; the definer's struct name, direct calls)

            headerRect.x1 = headerRect.x2;
        }
    }

    return 0;
}
#pragma optimize("", on)
