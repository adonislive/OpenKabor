#include "CTextureFont.h"
// 0x005862d0 CStmlWnd::DrawInRect (Mac, MMOBUGS DrawInRect(ArrayClass2<STextLine>*, CXRect) const): draws the lines in r, scrolled by
// HScrollPos / VScrollPos and clipped to the client clip rect: each element's text in its colour (link colours checked with IsLinkActive
// 0x00589130; a kind 6 link in user colour 0x146, GetUserColor 0x00437394), its icon (CTextureAnimation::Draw 0x00596270), coloured
// rects (DrawColoredRect 0x00574380), and each table's cells' lines, recursively
#include "Interlocked.h"

extern "C" int  GetUserColor(int idx);   // 0x00437394
void __stdcall ehVectorDestructorIterator(void* data, int sz, int n, void* dtor); // 0x005c64b0; destroyArrayElements (C++ linkage = may throw)

extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

struct CXRect_l { int x, y, w, h; };
struct CXRectArg {
    int x; int y, w, h;
};


#include "CXStr.h"

#include "CXWnd.h"   // CXWnd::DrawColoredRect; the file's own rect type is CXRect_l
#include "CTextureAnimation.h"
#include "CStmlWnd.h"   // the real class (DrawInRect is CStmlWnd::DrawInRect(ArrayClass2<STextLine>*, CXRect) const on it)
struct SLinkInfo {   // the 0x10-byte link record (LinkElements' element; CStmlWnd.h only declares it): its fields as ActivateLink 0x00588410's argument
                         // names them (0x00588410's ActionArgs_588410, which 0x00587a80 fills from this element)
    int   type;          // +0x00  the link's kind: ActivateLink switches on it; 6 draws in color 0x146 here
    int   param;         // +0x04
    CXStr str;           // +0x08
    int   userData;      // +0x0C
};

// By-value CXStr argument temp: its copy ctor is the OUT-OF-LINE 0x0040221d.
// Distinct type so only THIS site calls; ste/ce copies keep CXStr's inline ctor.




#pragma optimize("t", on)   // StyledTextElement under "t", so its dtor's copy is the binary's (0x00584200)
struct StyledTextElement {       // 0x28
    CTextureFont* font;  // +0
    int   f4;            // +4
    int   f8;            // +8
    int   xOff;          // +0xc
    int   f10;           // +0x10
    CXStr str;           // +0x14
    int   colorIndex;    // +0x18
    CTextureAnimation* anim; // +0x1c
    int   idx;           // +0x20
    int   f24;           // +0x24
    ~StyledTextElement() {

    }
};
#pragma optimize("", on)   // back to the file's state after it

#pragma optimize("t", on)   // /Ot from the first delete[] of the element, so its compiler-generated ??_E takes the original's /Ot form
struct StyledTextElement_2d0 { char pad[0x28]; ~StyledTextElement_2d0(); };   // the 0x28-byte element as its definer names it (dtor 0x00584200, ??1StyledTextElement_2d0@@QAE@XZ)
// Left on purpose (measured): StyledTextArray is a local copy of ArrayClass<StyledTextElement> with the copy ctor 0x00589390
// (CopyStyledTextElements) that a line copy calls and the dtor below; as ArrayClass.h's ArrayClass (no copy ctor) DrawInRect is 1648 bytes, not 1664.
struct StyledTextArray {         // ArrayClass<StyledTextElement>  (0x10)
    StyledTextElement* data;     // +0
    int count;                   // +4
    int alloc;                   // +8
    int flag;                    // +0xc  (copied by CopyStyledTextElements)
    void* CopyFrom(StyledTextArray* src);  // 0x00589390; CopyStyledTextElements
    StyledTextArray(StyledTextArray& src) { CopyFrom(&src); }   // 0x00589390
    // the real delete[] (was data->g_0x00589e60(3), a hand-written inline vector deleting dtor, removed as never called); 12 self-stores
    // (inline-budget weight, measured: 11..13 identical) make it a CALL of the compiler-generated ??_EStyledTextElement_2d0 (0x00589e60) as in the original
    ~StyledTextArray() { count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; if (data) delete[] (StyledTextElement_2d0*)data; data = 0; alloc = 0; count = 0; }
    StyledTextElement& operator[](int i) {
        if (i < count && i >= 0 && data) return data[i];
        return *data;
    }
};

struct STextLine {               // 0x1c -- implicit copy ctor copies ALL members
    StyledTextArray elements;    // +0 (0x10)
    int f10;                     // +0x10
    int f14;                     // +0x14
    int f18;                     // +0x18
};

struct Cell;
// Left on purpose (measured): the file never names STable, but it reads the rows (cont) of CStmlWnd's tables, so
// the type must be complete here: deleting it is a compile error. No header defines STable.
struct STable {                  // the 0x3C-byte table element (CStmlWnd::Tables): its rows array first, as ParseSTMLTable.cpp's STable has it
    ArrayClass2<ArrayClass2<Cell> > cont;   // +0x00  the rows (ParseSTMLTable's ContArr cont), each row its cells
    char rest[0x3c - 0x1c];      // the two strings (+0x1C, +0x38): not read here
};

// Left on purpose (measured): ArrayClass2V is a row's ArrayClass2<Cell> seen from +4 (its PageMask, PageShift, Pages, under ArrayClass2.h's names), through
// which the cell walk reads the cell it draws (as 0x00587a80's cq); with that cell read through the row itself
// (&row->Pages[m >> row->PageShift][row->PageMask & m]) DrawInRect is 1632 bytes, not 1664.
struct ArrayClass2V {
    unsigned int PageMask;       // == ArrayClass2 +4
    int PageShift;               // == +8
    Cell** Pages;                // == +0xc
};

struct Cell {                    // 0x2c
    ArrayClass2<STextLine> lines; // +0 the cell's lines
    CXRect_l rect;                 // +0x1c  x/y/w/h
};

struct ColorEntry {              // 0x10
    int f0;
    int f4;
    CXStr str;                   // +8
    int fC;
};

// Left on purpose: the definer's declaration -- 0x00589bc0 (ArrayClass2/0x00589bc0_ArrayClass2_SLinkInfo_GetElementRefIdx.cpp) is still defined on stub_0x00589bc0 under that link name (name_va.txt), so the call goes through it.
struct stub_0x00589bc0 {   // definer's declaration (0x00589bc0_ArrayClass2_SLinkInfo_GetElementRefIdx.cpp)
    int GetElementRefIdx(int key);   // 0x00589bc0
};

#pragma optimize("t", on)
// 0x005862d0
int CStmlWnd::DrawInRect(ArrayClass2<STextLine>* lines, CXRect r) const   // 0x005862d0 (was CStmlWnd::g_0x005862d0(ArrayClass2*, CXRectArg) + the second copy CStmlWnd_v::g_0x005862d0(ArrayClass2*, CXRect), the local non-template ArrayClass2)
{
    CXRect clip = GetClientClipRect();   // 0x00574c10

    int res;
    int i = 0;
    int rl; int k;   // Source shape: two separate ints, in eqgame's frame order
    int outerCount = lines->Count;
    for (; i < outerCount; i++) {
        {
            STextLine copied = lines->Pages[i >> lines->PageShift][(unsigned int)lines->PageMask & i];
            int cnt = copied.elements.count;
            int j = 0;
            for (; j < cnt; j++) {
                {
                    StyledTextElement ste = copied.elements[j];
                    int color;

                    if (ste.colorIndex < 0) {
                        color = ste.f4;
                    } else if (LinkElements.Count > ste.colorIndex) {
                        const ArrayClass2<SLinkInfo>* ct = &LinkElements;
                        if ((this->*(char (CStmlWnd::*)(ColorEntry) const)&CStmlWnd::IsLinkActive)(*(((stub_0x00589bc0*)ct)->*(ColorEntry* (stub_0x00589bc0::*)(int))&stub_0x00589bc0::GetElementRefIdx)(ste.colorIndex)) == 0) {   // 0x00589130, 0x00589bc0 (re-typed: the caller's ColorEntry types kept)
                            color = (int)0xff808080;
                        } else if (ste.colorIndex == PressedElementId) {
                            if (ste.colorIndex == HoverElementId) {
                                color = ALinkColor;
                            } else {
                                goto LAB_498;
                            }
                        } else if (ste.colorIndex == HoverElementId) {
                            color = MLinkColor;
                        } else {
                        LAB_498:
                            {
                                if (ct->Pages[ste.colorIndex >> ct->PageShift][ct->PageMask & ste.colorIndex].type == 6)   // the link element's kind
                                    color = GetUserColor(0x146);   // 0x00437394
                                else color = LinkColor;
                            }
                        }
                    }

                    CXStr* text = (CXStr*)&ste.str;
                    if (ste.anim != 0) {
                        struct SXY { int cx; int cy; } a;   // Source shape: a is copied first and its address never taken, so its unread cx store stays, as eqgame has it
                        a = *(SXY*)&ste.anim->Size;
                        SXY sz;                               // copied after a
                        sz = *(SXY*)&ste.anim->Size;
                        int rx = r.left;   // Source shape: r.left named in the icon block
                        int ry = r.top;
                        int ci = ste.colorIndex;
                        if (ci >= 0 && ci < LinkElements.Count) {
                            int drawX = ste.xOff - HScrollPos;
                            int x = drawX - 1 + rx;
                            int rY = (copied.f10 - VScrollPos) - a.cy - 1 + ry;
                            int aw2 = sz.cx;
                            aw2 -= HScrollPos;
                            int rw = aw2 + ste.xOff + 1 + rx;
                            int y = (copied.f10 - VScrollPos) + 1 + ry;
                            int rh = y;
                            res = CXWnd::DrawColoredRect(CXRect(x, rY, rw, rh), color, clip); // 0x00574380
                            if (res < 0) { goto LDone; }
                        }
                        int dxa = (ste.xOff - HScrollPos) + r.left;            // Source shape: CTextureAnimation::Draw 0x00596270's x and y named before the call, as eqgame computes them first
                        int ay = (copied.f10 - VScrollPos) - a.cy + ry;     // (y, before the clip copy)
                        res = (ste.anim->*(int (CTextureAnimation::*)(int, int, CXRect_l, int, int) const)(int (CTextureAnimation::*)(CXPoint, CXRect, unsigned long, unsigned long) const)&CTextureAnimation::Draw)(dxa, ay, *(CXRect_l*)&clip, -1, (int)0xff000000);   // 0x00596270, re-typed on purpose: x and y as two ints and this file's own rect type, as eqgame passes them (measured: a CXPoint argument reorders the pushes and adds a frame slot)
                        if (res < 0) { goto LDone; }
                    } else {
                        if (ste.idx != -1) {
                            ArrayClass2<ArrayClass2<Cell> >* tbl;
                            if (ste.idx < Tables.count && ste.idx >= 0 && Tables.data != 0)
                                tbl = &Tables.data[ste.idx].cont;   // table i's rows
                            else
                                tbl = &Tables.data->cont;
                            int runningTop = copied.f14 + r.top;
                            CXRectArg sr;
                            sr.x = sr.y = sr.w = sr.h = 0;
                            int m;
                            k = 0;
                            for (; k < tbl->Count; k++) {
                                {
                                    rl = r.left;
                                    m = 0;
                                    ArrayClass2<Cell>* row = &tbl->Pages[k >> tbl->PageShift][tbl->PageMask & k];
                                    for (; m < row->Count; ) {   // m++ in the body, as in HandleLButtonUpLinesInRect 0x00587a80
                                        {
                                            CXRect_l* cr = &row->Pages[m >> row->PageShift][row->PageMask & m].rect;
                                            // as 0x00587a80's cell loop: copy the cell rect, then add up x, w (rl) and h, y (top)
                                            sr.x = cr->x; sr.y = cr->y; sr.w = cr->w; sr.h = cr->h;
                                            sr.x += rl;
                                            sr.w += rl;
                                            sr.h += runningTop;
                                            sr.y += runningTop;
                                            ArrayClass2V* rv = (ArrayClass2V*)((char*)row + 4);
                                            Cell* sub = &rv->Pages[m >> rv->PageShift][rv->PageMask & m];
                                            res = DrawInRect(&sub->lines, *(CXRect*)&sr);
                                            if (res < 0) { goto LDone; }
                                            rl = sr.w;
                                            m++;
                                            row = &tbl->Pages[k >> tbl->PageShift][tbl->PageMask & k];
                                        }
                                    }
                                    runningTop = sr.h;
                                }
                            }
                        } else {
                            int h = ((CTextureFont*)(ste.font))->GetHeight();
                            int yPos = ((copied.f10 - VScrollPos) - h) + r.top;
                            if (yPos > (r.top - h) && yPos < r.bottom) {
                                CTextureFont* f = ste.font;
                                if (f != 0) {
                                res = f->DrawWrappedText(*text, (ste.xOff - HScrollPos) + r.left, yPos,
                                                               ((HScrollPos - ste.xOff) - r.left) + 5 + r.right,
                                                               clip, color, 1, 0);
                                if (res < 0) { goto LDone; }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    res = 0;
LDone:
    return res;
}
