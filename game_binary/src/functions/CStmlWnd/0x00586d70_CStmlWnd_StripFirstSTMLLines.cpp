// Left on purpose (measured): a local declaration of ArrayClass2.h's template, with the header's fields; on ArrayClass2.h
// itself this object defines the header's inline page-size init itself instead of calling 0x00592840.
#define ARRAYCLASS2_H   // this file's own ArrayClass2 declaration stands in for ArrayClass2.h (CStmlWnd.h includes it; its inline template changes this function's calls), as 0x00578a60 does for CUITextureInfo.h
template <class T> class ArrayClass2 {   // declaration only: the compiler-generated copy ?Init@?$ArrayClass2@VCXStr@@@@QAEXH@Z (0x00592840; defined by 0x005ad890's object, compiler_generated.txt)
public: void Init(int pageSize);   // 0x00592840
    int PageSize; int PageMask; int PageShift; T** Pages; int Count; int PageCount; bool Valid;   // ArrayClass2.h's fields (0x1C bytes, so CStmlWnd's members keep their offsets)
};
#include "CXWnd.h"
#include "ArrayContainer.h"
#include "ArrayClass.h"
// Left on purpose: the definer's declaration -- 0x0058a230 (ArrayClass2/0x0058a230_ArrayClass2_STextLine_GetElementRefIdx.cpp) is still defined on HT_1c_t under that link name (name_va.txt), so the call goes through it.
struct HT_1c_t { int GetElementRefIdx(int idx); };   // 0x0058a230; definer's declaration (?GetElementRefIdx@HT_1c_t@@QAEHH@Z)
// 0x00586d70 CStmlWnd::StripFirstSTMLLines (Mac, MMOBUGS StripFirstSTMLLines(int)): takes the first n lines (each up to a "<br>") off
// Text, parses them to measure them (ParseSTML 0x005826a0), removes that many lines from the top of the line array and moves the rest
// (and TotalHeight) up by their height
#include "Interlocked.h"
#pragma optimize("gty", on)


class CXStr;
// (local struct CXRect: now CXRect.h)

#include "CXStr.h"

struct StyledOutput {                        // ParseSTML return block
    int f00, f04;                            // +0x00, +0x04
};

// was StyledOutput +0x18..+0x30: its own local; its unwind destroys it with 0x005898e0
struct StyledTextElement_2d0;                // the 0x28-byte element of a text line (STextLine/0x00589440)
struct stub_destroyStyledTextElementsArray {   // the 0x1c-byte text line (STextLine/0x00589440's fields): destructor 0x00589460
    ArrayClass<StyledTextElement_2d0> Elements;   // +0x00  its elements (0x28 each)
    int f10;                                      // +0x10
    int f14;                                      // +0x14
    int f18;                                      // +0x18
    ~stub_destroyStyledTextElementsArray();
};
// Left on purpose: HTContainer_6d70 is a local look-alike of ArrayClass2 (ArrayClass2.h's fields, 0x1C bytes) with this
// function's own construction / copy forms; ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change
// their code (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HTContainer_6d70 {
    int PageSize;                                       // +0x00
    int PageMask;                                       // +0x04
    int PageShift;                                      // +0x08
    stub_destroyStyledTextElementsArray** Pages;        // +0x0c
    int Count;                                          // +0x10
    int PageCount;                                      // +0x14
    bool Valid;                                         // +0x18
    HTContainer_6d70() { ((ArrayClass2<CXStr>*)this)->Init(0x20); }   // 0x00592840
    void Reset() {   // the ArrayClass2<STextLine>::Reset shape (ArrayClass2.h: ~ArrayClass2() { Reset(); })
        int x = 0;
        if (PageCount > 0) {
            do {
                if (Pages[x] != 0) {
                    DelOne(x);   // was ((ArrayContainer*)(StyledElem*)elements[x])->destroyStyledTextElements(3) -- the hand-written ??_E 0x0058a020
                }
                x = x + 1;
            } while (x < PageCount);
        }
        ::operator delete(Pages);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
    void DelOne(int x) { Valid = Valid; Valid = Valid; Valid = Valid; Valid = Valid; Valid = Valid; Valid = Valid; Valid = Valid; Valid = Valid; delete[] Pages[x]; }   // the page's delete[] -- with the 8 self-stores (inline-budget weight, measured: 6 -> the ??_E inlines, 8 and 10 identical) it is a CALL of the compiler-generated ??_Estub_destroyStyledTextElementsArray (0x0058a020), as in the original
    ~HTContainer_6d70() { Reset(); }   //
};

struct StyledRow {
};

// Left on purpose (measured): GridAlias / GridAlias2 / GridAlias3 read StyledElements' own fields (PageMask +0x04,
// PageShift +0x08, Pages +0x0C, Count +0x10; ArrayClass2.h's names) from bases 4, 8 and 12 bytes in. Written on StyledElements itself
// (LineAt(g, 1) - LineAt(g, 0), g->Pages != 0, j < g->Count - 1), the compiler shares the shift and page loads between [1] and [0] and
// the pages null test, where eqgame reloads them: build 0 of 4. The different bases keep the loads apart.
struct GridAlias {                           // sub-object view at grid+0x04
    unsigned int PageMask;                   // +0x104
    int PageShift;                           // +0x108
    stub_destroyStyledTextElementsArray** Pages;   // +0x10c
    int Count;                               // +0x110
    int PageCount;                           // +0x114
    stub_destroyStyledTextElementsArray& AtA(int i) { return Pages[i >> PageShift][PageMask & i]; }   // element accessor through this view (ArrayClass2<T>::operator[] shape)
};

struct GridAlias2 {                          // sub-object view at grid+0x08
    int PageShift;                           // +0x108
    stub_destroyStyledTextElementsArray** Pages;   // +0x10c
    int Count;                               // +0x110
    int PageCount;                           // +0x114
};

struct GridAlias3 {                          // sub-object view at grid+0x0c
    stub_destroyStyledTextElementsArray** Pages;   // +0x10c
    int Count;                               // +0x110
    int PageCount;                           // +0x114
};

inline stub_destroyStyledTextElementsArray& LineAt(ArrayClass2<stub_destroyStyledTextElementsArray>* a, int i) { return a->Pages[i >> a->PageShift][a->PageMask & i]; }   // StyledElements' element i (ArrayClass2<T>::operator[] shape)

inline stub_destroyStyledTextElementsArray* CellAt(stub_destroyStyledTextElementsArray** arr, int shift, unsigned int mask, int i) { return &arr[i >> shift][mask & i]; }   // element accessor with the three views' fields (ArrayClass2 operator[] shape)
#include "CStmlWnd.h"   // was a local view of CStmlWnd (flags58 / text / grid / f118 / field11c)

// inline-budget weight (dead self-stores, no code): with the real CStmlWnd the page delete[]'s ??_E is otherwise
// inlined; this spends VC6's per-function inline budget so it stays a CALL as in the original
inline void Burn_586d70(CStmlWnd* w) { w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; w->WindowStyleFlags = w->WindowStyleFlags; }
// 0x00586d70
void CStmlWnd::StripFirstSTMLLines(int n)
{
    Burn_586d70(this);
    CXStr searchStr("<br>");   // 0x0062aca4
    CXStr result;

    if (n > 0) {
        CXStr* t = &this->Text;
        int remaining = n;
        do {
            int* pos = 0;
            if (t->Find(searchStr, (int&)pos)) {   // 0x00578370
                pos = pos + 1;
                result += t->Copy(0, (int)pos);   // CXStr::operator+=(const CXStr&) 0x005770d0
                t->Delete(0, (int)pos);
            }
            --remaining;
        } while (remaining != 0);

        if (result.rep != 0 && ((int*)result.rep)[2] > 0) {
            StyledOutput out;
            HTContainer_6d70 outHt;
            unsigned int flags = this->WindowStyleFlags & 0x10000;
            int acc = 0;
            (this->*(void (CStmlWnd::*)(StyledOutput*, CXStr, HTContainer_6d70*, CXRect, unsigned int))&CStmlWnd::ParseSTML)(&out, result, &outHt, ((CXWnd*)(this))->GetClientClipRect(), flags); // 0x00574c10; 0x005826a0 (definer returns RetStr by value; the caller's hidden-pointer form kept)

            n = 0;
            if (outHt.Count > 0) {
                ArrayClass2<stub_destroyStyledTextElementsArray>* g = &StyledElements;   // +0x100
                do {
                    int gridCount = g->Count;
                    GridAlias* a = (GridAlias*)((char*)g + 4);   // left on purpose: the views' measured reason is above struct GridAlias (the same for b and c)
                    acc += a->AtA(1).f14   // element accessor
                         - LineAt(g, 0).f14;   // element accessor
                    GridAlias2* b = (GridAlias2*)((char*)g + 8);
                    if (gridCount > 0 && b->Pages != 0) {
                        int j = 0;
                        int cm1 = gridCount - 1;
                        if (cm1 > 0) {
                            GridAlias3* c = (GridAlias3*)((char*)g + 12);
                            do {
                                // Left on purpose: 0x0058a230 is ArrayClass2<STextLine>::GetElementRefIdx, defined in ArrayClass2/0x0058a230 under the
                                // definer's name HT_1c_t (link name ?GetElementRefIdx@HT_1c_t@@QAEHH@Z); this file's ArrayClass2 declares no such member, so the call goes through that name.
                                ((ArrayContainer*)(((StyledRow*)((HT_1c_t*)(g))->GetElementRefIdx(j))))->copyStyledTextArray( // 0x0058a230; 0x00589f30
                                    (StyledRow*)CellAt(c->Pages, b->PageShift, g->PageMask, j + 1));   // element accessor
                                j = j + 1;
                            } while (j < c->Count - 1);
                        }
                        g->Count = g->Count - 1;
                    }
                    n = n + 1;
                } while (n < outHt.Count);
            }

            int k = 0;
            if (StyledElements.Count > 0) {
                do {
                    LineAt(&StyledElements, k).f14 -= acc;   // element accessor
                    LineAt(&StyledElements, k).f10 -= acc;   // element accessor
                    k = k + 1;
                } while (k < StyledElements.Count);
            }

            this->TotalHeight -= acc;

        }
    }
}
#pragma optimize("", on)
