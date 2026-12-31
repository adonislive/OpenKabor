#include "ArrayContainer.h"

// Left on purpose: the definer's declaration -- 0x0058a2d0, the line array's resize (ArrayClass<StyledTextElement>), is defined
// on StyledTextArray_2d0 under that link name (name_va.txt; CStmlWnd/0x0058a2d0), so the call goes through it.
struct StyledTextArray_2d0 { void resizeStyledTextArray(int newCount); };   // 0x0058a2d0; definer's declaration (?resizeStyledTextArray@StyledTextArray_2d0@@QAEXH@Z)
// 0x00589f30 STextLine::operator= (MMOBUGS operator=(const STextLine&)), on the stand-in ArrayContainer::copyStyledTextArray: a text
// line takes src's elements (its own freed, then AssureExact 0x0058a2d0 to src's count and each 0x28-byte element copied, its string
// by CXStr::operator= 0x00576140) and its three ints, and returns itself; StripFirstSTMLLines 0x00586d70 and STable::operator=
// 0x0058a610 call it

extern "C" {
}
struct StyledTextElement_2d0 {   // the 0x28-byte element as the definer names it: its destructor is 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ)
    char pad[0x28];
    ~StyledTextElement_2d0();
};

#include "CXStr.h"

struct StyledTextElement_9f30 {
    int f00, f04, f08, f0c, f10;
    CXStr str;        // +0x14
    int f18, f1c, f20, f24;
};

#include "ArrayClass.h"
struct stub_0x00589f30_v {   // the text line (this and src): its elements, then the line's three ints
    ArrayClass<StyledTextElement_9f30> Elements;   // +0x00  the line's elements (0x28 each)
    int f10;                            // +0x10
    int f14;                            // +0x14
    int f18;                            // +0x18
};

#pragma optimize("t", on)
void* ArrayContainer::copyStyledTextArray(void* src)   // 0x00589f30
{
    int zero = 0;
    if (((stub_0x00589f30_v*)this) != ((stub_0x00589f30_v*)src)) {
        StyledTextElement_9f30* old = ((stub_0x00589f30_v*)this)->Elements.data;
        delete[] (StyledTextElement_2d0*)old;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
        ((stub_0x00589f30_v*)this)->Elements.data = (StyledTextElement_9f30*)zero;
        ((stub_0x00589f30_v*)this)->Elements.alloc = zero;
        ((stub_0x00589f30_v*)this)->Elements.count = zero;
        if (((stub_0x00589f30_v*)src)->Elements.count != zero) {
            ((StyledTextArray_2d0*)(((stub_0x00589f30_v*)this)))->resizeStyledTextArray(((stub_0x00589f30_v*)src)->Elements.count);   // 0x0058a2d0
            if (((stub_0x00589f30_v*)this)->Elements.data != (StyledTextElement_9f30*)zero) {
                int i = 0;
                if (((stub_0x00589f30_v*)src)->Elements.count > 0) {
                    do {
                        StyledTextElement_9f30* s = &((stub_0x00589f30_v*)src)->Elements.data[i];
                        StyledTextElement_9f30* d = &((stub_0x00589f30_v*)this)->Elements.data[i];
                        d->f00 = s->f00;
                        d->f04 = s->f04;
                        d->f08 = s->f08;
                        d->f0c = s->f0c;
                        d->f10 = s->f10;
                        ((CXStr*)(&d->str))->operator=(*(CXStr*)(&s->str)); // 0x00576140
                        d->f18 = s->f18;
                        d->f1c = s->f1c;
                        d->f20 = s->f20;
                        d->f24 = s->f24;
                        i++;
                    } while (i < ((stub_0x00589f30_v*)src)->Elements.count);
                }
            }
            ((stub_0x00589f30_v*)this)->Elements.count = ((stub_0x00589f30_v*)src)->Elements.count;
        }
    }
    ((stub_0x00589f30_v*)this)->f10 = ((stub_0x00589f30_v*)src)->f10;
    ((stub_0x00589f30_v*)this)->f14 = ((stub_0x00589f30_v*)src)->f14;
    ((stub_0x00589f30_v*)this)->f18 = ((stub_0x00589f30_v*)src)->f18;
    return this;
}
// Link-steering item, NOT recovered source (CStml tables cluster, the owner helper of the de-define rows
// 0x0058a020 / 0x0058a080 / 0x0058a0e0): eqgame's run after this function holds three compiler-made vector deleting dtors. The
// helpers are never called (/OPT:REF drops them); at inline_depth(0) under "t" each delete[] calls the ??_E instead of
// expanding it, so VC6 makes the ??_E here in eqgame's /Ot form and order. The element dtors are declared only (called out of line).
struct stub_destroyStyledTextElementsArray { ~stub_destroyStyledTextElementsArray(); char d[0x1c]; };   // dtor 0x00589460
struct STable { ~STable(); char d[0x3c]; };                                                             // dtor 0x00585c30
struct stub_0x0058a1c0 { ~stub_0x0058a1c0(); char d[0x14]; };                                           // dtor 0x0058a1c0
#pragma inline_depth(0)
void tu_context_00589f30_1(stub_destroyStyledTextElementsArray* p) { delete[] p; }   // Link-steering item, NOT recovered source
void tu_context_00589f30_2(STable* p) { delete[] p; }                                 // Link-steering item, NOT recovered source
void tu_context_00589f30_3(stub_0x0058a1c0* p) { delete[] p; }                        // Link-steering item, NOT recovered source
#pragma inline_depth()
#pragma optimize("", on)
