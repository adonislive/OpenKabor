// Left on purpose: the definer's declaration -- 0x0058a2d0, the line array's resize (ArrayClass<StyledTextElement>), is defined
// on StyledTextArray_2d0 under that link name (name_va.txt; CStmlWnd/0x0058a2d0), so the call goes through it.
struct StyledTextArray_2d0 {   // definer's declaration (?resizeStyledTextArray@StyledTextArray_2d0@@QAEXH@Z)
    void resizeStyledTextArray(int newCount);   // 0x0058a2d0
};
// 0x005812d0 CStmlWnd::AddNewTextLine (Mac AddNewTextLine(SParseVariables*, ArrayClass2<STextLine>*)); member function
// Dest base read through a base-pointer-identity view (newElement - 4) => must-load
// (mov ecx,[ebp]); source base read with `cur` itself as the base (disp 0) keeps the
// lea+fold path (lea eax,[esi+0x3c]; mov esi,[eax]).

struct StyledTextElement_2d0 {   // the 0x28-byte element: destructor 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ), constructor 0x0058a450
    char pad[0x28];
    ~StyledTextElement_2d0();
};

#include "CXStr.h"

struct StyledTextElement_st { // 0x28 bytes
    int field00;
    int field04;
    int field08;
    int field0c;
    int field10;
    CXStr text;   // +0x14
    int field18;
    int field1c;
    int field20;
    int field24;
};

#include "ArrayClass.h"
struct StmlPageEntry_st { // 0x1c = 28 bytes: a text line
    ArrayClass<StyledTextElement_st> Elements;   // +0x00  the line's elements (0x28 each)
    int field10;                    // +0x10
    int field14;                    // +0x14
    int field18;                    // +0x18
};

// Left on purpose (measured): DView is the new line seen from 4 bytes before it, so the copy loop reads the line's element pointer
// as dv->data (a pointer one int into the view); through newElement->Elements.data instead the function's code changes (same size).
struct DView {
    int                   pad;      // -0x04
    StyledTextElement_st* data;     //  0x00 (ArrayClass's data)
};


struct HashTabOfHE28b {   // the definer's declaration (?resizeHashTableForNewIndex@HashTabOfHE28b@@QAEXI@Z, 0x0058ab70)
    void resizeHashTableForNewIndex(unsigned int newCapacity);
};

struct TextLayout_st {
    int field00;          // +0x00
    int field04;          // +0x04
    int field08;          // +0x08
    char pad0c[0x3c-0xc];
    StmlPageEntry_st cur; // +0x3c
    int field58;          // +0x58
};

#define HEADY(Z) \
    int zero = 0; \
    StmlPageEntry_st* cur = &textLayout->cur; \
    textLayout->cur.field10 = textLayout->field08 + textLayout->field00; \
    int elementIndex = container->Count; \
    if (elementIndex >= 0) { \
        ((HashTabOfHE28b*)container)->resizeHashTableForNewIndex(elementIndex + 1);   /* 0x0058ab70 */ \
        if (container->Valid) container->Count = elementIndex + 1; \
        if (container->Valid) { \
            { \
            StmlPageEntry_st* newElement = &container->Pages[elementIndex >> container->PageShift][container->PageMask & elementIndex]; \
            DView* dv = (DView*)((char*)newElement - 4); \
            if (newElement != &textLayout->cur) { \
                StyledTextElement_st* existing = newElement->Elements.data; \
                if (existing != (StyledTextElement_st*)Z) { \
                    delete[] (StyledTextElement_2d0*)existing; /* ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3; the explicit if keeps the copy loop's registers (without it 357 B vs 359 B); g_0x005c64b0(existing, 0x28, cnt, g_0x00584200); ::operator delete((int*)existing - 1) */ \
                } \
                newElement->Elements.data = (StyledTextElement_st*)Z; \
                newElement->Elements.alloc  = Z; \
                newElement->Elements.count    = Z; \
                if (cur->Elements.count != Z) { \
                    ((StyledTextArray_2d0*)(newElement))->resizeStyledTextArray(cur->Elements.count);   /* 0x0058a2d0 */ \
                    if (newElement->Elements.data != (StyledTextElement_st*)Z) { \
                        int i = Z; \
                        if (cur->Elements.count > 0) {

#define TAIL \
                        } \
                    } \
                    newElement->Elements.count = cur->Elements.count; \
                } \
            } \
            newElement->field10 = cur->field10; \
            newElement->field14 = cur->field14; \
            newElement->field18 = cur->field18; \
            } \
        } \
    } \
    unsigned h = textLayout->field58; \
    unsigned w = textLayout->field04; \
    textLayout->field58 = h > w ? h : w;

#define CPY(d, s) \
    d->field00 = s->field00; \
    d->field04 = s->field04; \
    d->field08 = s->field08; \
    d->field0c = s->field0c; \
    d->field10 = s->field10; \
    ((CXStr*)(&d->text))->operator=(*(CXStr*)(&s->text)); /* 0x00576140 */ \
    d->field18 = s->field18; \
    d->field1c = s->field1c; \
    d->field20 = s->field20; \
    d->field24 = s->field24;

#pragma optimize("t", on)

#include "CStmlWnd.h"   // the one definition at 0x005812d0, a member (this in ECX, unused) as both callers call it -- was the stdcall C function _g_0x005812d0@8, then the view CStmlWnd_l::g_0x005812d0
#define textLayout ((TextLayout_st*)p4)
#define container ((ArrayClass2<StmlPageEntry_st>*)c)   // the text lines
void CStmlWnd::AddNewTextLine(SParseVariables* p4, ArrayClass2<STextLine>* c)   // 0x005812d0
{
    HEADY(0)
        do {
            StyledTextElement_st* s = cur->Elements.data + i;
            StyledTextElement_st* d = &dv->data[i];
            CPY(d, s)
            i++;
        } while (i < cur->Elements.count);
    TAIL
}
#undef textLayout
#undef container
