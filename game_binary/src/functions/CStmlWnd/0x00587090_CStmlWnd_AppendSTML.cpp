// the local declaration of ArrayClass2 was removed -- CStmlWnd.h now brings ArrayClass2.h (its members are ArrayClass2<T>), whose class this file now uses
class CXStr;
#include "CStmlWnd.h"
#include "CXWnd.h"
#include "ArrayContainer.h"
struct StyledTextBucket;
// Left on purpose: the definer's declaration -- 0x0058a460 (ArrayClass2/0x0058a460_ArrayClass2_STextLine_SetElementIdx.cpp) is still defined on StyledHashTable under that link name (name_va.txt), so the call goes through it.
struct StyledHashTable { void SetElementIdx(int index, StyledTextBucket* element); };   // 0x0058a460; definer's declaration (?SetElementIdx@StyledHashTable@@QAEXHPAUStyledTextBucket@@@Z)
#include "CTextureFont.h"
// Left on purpose: the definer's declaration -- 0x00589390, the line array's copy (ArrayClass<StyledTextElement>; ArrayClass.h
// declares no copy ctor), is defined on StyledTextArray under that link name (name_va.txt; STextLine/0x00589390), so the call goes through it.
struct StyledTextArray { void* CopyFrom(StyledTextArray* source); };   // 0x00589390; definer's declaration (?CopyFrom@StyledTextArray@@QAEPAXPAU1@@Z)
// 0x00587090 CStmlWnd::AppendSTML (MMOBUGS CStmlWnd__AppendSTML, Mac AppendSTML(CXStr)): sets s's encoding to 1, adds it to Text and,
// while the window is visible (IsReallyVisible 0x00573c30), parses it (ParseSTML 0x005826a0) and appends its lines below the others
// (TotalHeight and TotalWidth grow); with MaxLines set, strips the lines above that many line heights (StripFirstSTMLLines 0x00586d70);
// sets the scroll ranges; returns the text's width and height
#include "Interlocked.h"
#pragma optimize("t", on)

#include "CXStr.h"

// (local struct CXRect: now CXRect.h)




struct stub_destroyStyledTextElementsArray { char pad[0x1c]; ~stub_destroyStyledTextElementsArray(); };   // the 0x1c-byte element: destructor 0x00589460
// Left on purpose (measured): StyledTextHash is ArrayClass2.h's layout and field names with this function's own dtor, whose copy
// the link de-defines onto ~ArrayClass2<stub_destroyStyledTextElementsArray> (dedefine.txt line 193). Declared as that ArrayClass2 itself,
// this object makes the vector deleting dtor before the dtor copy (the two swap places) and its Init under another name.
struct StyledTextElement;
struct StyledTextHash {   // ArrayClass2.h's field names; its elements are text lines
    int  PageSize;                  // +0x00
    int  PageMask;                  // +0x04
    int  PageShift;                 // +0x08
    StyledTextElement** Pages;      // +0x0c
    int  Count;                     // +0x10
    int  PageCount;                 // +0x14
    int  Valid;                     // +0x18
    StyledTextHash(int size) { ((ArrayClass2<CXStr>*)this)->Init(size); }   // 0x00592840
    void Reset() {   // the ArrayClass2<STextLine>::Reset shape (ArrayClass2.h: ~ArrayClass2() { Reset(); }) -- the extra inline level puts the delete[]'s ??_E one level deeper
        for (int i = 0; i < PageCount; i++)
            if (Pages[i]) delete[] (stub_destroyStyledTextElementsArray*)Pages[i];   // was ((ArrayContainer*)(StElem*)buckets[i])->destroyStyledTextElements(3) -- the hand-written ??_E 0x0058a020; now a CALL of the compiler-generated ??_Estub_destroyStyledTextElementsArray (0x0058a020, emitted here)
        ::operator delete(Pages);  // 0x005c63b3
        Pages = 0; PageCount = 0; Count = 0;
    }
    ~StyledTextHash() { Reset(); }   // 
};

inline StyledTextElement* LineAt(ArrayClass2<stub_destroyStyledTextElementsArray>* lines, int i)   // line i of StyledElements (its page, then the 0x1C-byte slot); an inline function as the original's code needs (written out in place, the page reads are shared and the code changes)
{
    return (StyledTextElement*)&lines->Pages[i >> lines->PageShift][lines->PageMask & i];
}

// Left on purpose (measured): StyledTextElement here is a text line (0x1C; a page element of StyledElements) whose ArrayClass of
// elements is written out as its fields (data / count / alloc / flag, ArrayClass.h's names): the local copy t below is built by the copy 0x00589390 and freed by hand. With an
// ArrayClass<StyledTextElement_2d0> member instead, ArrayClass's own ctor and dtor run around t: the function is 800 bytes, not 816.
struct StyledTextElement_2d0;
struct StyledTextElement {
    StyledTextElement_2d0* data;   // +0x00 the elements (0x28 bytes each)
    int   count;         // +0x04
    int   alloc;
    int   flag;
    int   f10;
    int   f14;
    int   f18;
};


struct Metrics {
    int maxWidth;
    int totalHeight;
};

struct CXPoint {
    int x, y;
    CXPoint(int x_, int y_) { y = y_; x = x_; }
};

//   -> the compiler's own ??_M + ~StyledTextElement_2d0 (0x00584200) through delete[] below
struct StyledTextElement_2d0 {   // the 0x28-byte element: destructor 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ), constructor 0x0058a450
    CTextureFont* font;   // +0x00 (as DrawInRect 0x005862d0 names it)
    char pad04[0x24];
    ~StyledTextElement_2d0();
};

// inline-budget weight (measured: 4 calls; 2 -> the ??_E inlines, 6 -> Reset is declined). Each call inlines to nothing
// (dead self-stores) and spends VC6's per-function inline budget, so the ??_E below is declined into a CALL as in the original
inline void Burn_587090(CStmlWnd* w) { w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; }

#include "CXSize.h"
CXSize CStmlWnd::AppendSTML(CXStr s)   // 0x00587090
{
    Burn_587090(this); Burn_587090(this); Burn_587090(this); Burn_587090(this);   // inline-budget weight (measured: 4 calls; 2 -> the ??_E inlines, 6 -> Reset is declined). Each call inlines to nothing (dead self-stores) and spends VC6's per-function inline budget, so the ??_E above is declined into a CALL as in the original
    int i = 0;
    if (s.GetEncoding() != 1)
        s.SetEncoding(1);
    Text += s;   // CXStr::operator+=(const CXStr&) 0x005770d0
    if (((CXWnd*)this)->IsReallyVisible()) { // 0x00573c30
        StyledTextHash ht(0x20);
        int flags = WindowStyleFlags & 0x10000;
        Metrics m;
        {
            CXRect rc;
            (this->*(void (CStmlWnd::*)(Metrics*, CXStr, StyledTextHash*, CXRect, int))&CStmlWnd::ParseSTML)(&m, s, &ht, ((CXWnd*)this)->GetClientClipRect(), flags); // 0x00574c10; 0x005826a0 (definer returns RetStr by value; the caller's hidden-pointer form kept)
        }
        int h = TotalHeight;
        if (ht.Count > 0) {
            ArrayClass2<stub_destroyStyledTextElementsArray>* c = &StyledElements;
            do {
                ht.Pages[i >> ht.PageShift][ht.PageMask & i].f14 += h;
                ht.Pages[i >> ht.PageShift][ht.PageMask & i].f10 += h;
                StyledTextElement* el = &ht.Pages[i >> ht.PageShift][ht.PageMask & i];
                ((StyledHashTable*)(c))->SetElementIdx(c->Count, (StyledTextBucket*)((int*)el));   // 0x0058a460
                i++;
            } while (i < ht.Count);
        }
        i = 0;
        TotalHeight += m.totalHeight;
        TotalWidth = TotalWidth > m.maxWidth ? TotalWidth : m.maxWidth;
        if (MaxLines > 0 && StyledElements.Count > 0) {
            int lineH = 0xc;
            StyledTextElement_2d0* ea = 0;
            StyledTextElement* e2;
            if ((LineAt(&StyledElements, i))->count > 0) {
                e2 = LineAt(&StyledElements, i);
                if (e2->count > 0 && e2->data != 0) {
                    ea = e2->data;
                } else {
                    ea = e2->data;
                }
                lineH = ea->font->GetHeight();   // the first element's font
            } else {
                StyledTextElement* e3 = LineAt(&StyledElements, i);
                StyledTextElement t;
                ((StyledTextArray*)(&t))->CopyFrom((StyledTextArray*)(e3));   // 0x00589390
                t.f10 = e3->f10;
                t.f14 = e3->f14;
                t.f18 = e3->f18;
                delete[] t.data;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
                t.data = 0; t.alloc = 0; t.count = 0;
            }
            int rem = TotalHeight - MaxLines * lineH;
            if (rem > 0) {
                int n = rem / lineH;
                if (n < 1) n = 1;
                this->StripFirstSTMLLines(n);   // 0x00586d70
            }
        }
        this->CalculateVSBRange(TotalHeight); // 0x005869c0
        this->CalculateHSBRange(TotalWidth); // 0x00586a20
    }
    return CXSize(TotalWidth, TotalHeight);
}
