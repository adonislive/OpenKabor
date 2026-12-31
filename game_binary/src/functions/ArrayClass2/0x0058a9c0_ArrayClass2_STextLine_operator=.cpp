// Left on purpose: ArrayClass2<STextLine>::operator= (this file's name), still defined on the file-local stand-in(s) below
// under the link name name_va.txt / ui_members.txt give it, which its callers also declare. STextLine has no class definition in
// include/ (CStmlWnd.h forward-declares only STextLine and STable), so ArrayClass2.h's member cannot be instantiated for it yet.
struct HashTabOfHE28b { void resizeHashTableForNewIndex(unsigned int newCapacity); };   // definer's declaration (?resizeHashTableForNewIndex@HashTabOfHE28b@@QAEXI@Z)
// Left on purpose: the definer's declaration -- 0x0058a2d0, the line array's resize (ArrayClass<StyledTextElement>), is defined
// on StyledTextArray_2d0 under that link name (name_va.txt; CStmlWnd/0x0058a2d0), so the call goes through it.
struct StyledTextArray_2d0 { void resizeStyledTextArray(int newCount); };   // 0x0058a2d0; definer's declaration (?resizeStyledTextArray@StyledTextArray_2d0@@QAEXH@Z)
// 0x0058a9c0 ArrayClass2<STextLine>::operator= (Mac operator=(const ArrayClass2<STextLine>&)), on the stand-in
// StyledTextHashTable::CopyFrom: a text line array takes src's lines (Assure 0x0058ab70 to src's count, each line's copy inline: its
// elements by AssureExact 0x0058a2d0 and an element-by-element copy, then its three ints) and returns itself; ParseSTMLTable
// 0x00584540 calls it

extern "C" {
}
struct StyledTextElement_2d0 {   // the 0x28-byte element as the definer names it: its destructor is 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ)
    char pad[0x28];
    ~StyledTextElement_2d0();
};

#include "CXStr.h"

struct StyledTextElement {       // 0x28 bytes
    int f0, f4, f8, fC, f10;
    CXStr f14;
    int f18, f1C, f20, f24;
};

#include "ArrayClass.h"
struct StyledTextArray {         // the text line (0x1C): its elements, then the line's three ints (as STextLine/0x00589f30)
    ArrayClass<StyledTextElement> Elements;   // +0x00  the line's elements (0x28 each)
    int f10;                     // +0x10
    int f14;                     // +0x14
    int f18;                     // +0x18
};

// Left on purpose: see the note at the top of this file.
struct StyledTextHashTable {     // this / src: ArrayClass2<STextLine> (ArrayClass2.h's field names) under the definer's link name
    int PageSize;                // +0x00
    unsigned int PageMask;       // +0x04
    int PageShift;               // +0x08
    StyledTextArray** Pages;     // +0x0c
    int Count;                   // +0x10
    int PageCount;               // +0x14
    char Valid;                  // +0x18
    StyledTextHashTable* CopyFrom(StyledTextHashTable* src);   // 0x0058a9c0
};

#pragma optimize("t", on)
StyledTextHashTable* StyledTextHashTable::CopyFrom(StyledTextHashTable* src)   // 0x0058a9c0
{
    int zero = 0;
    int index, elementIndex;
    if (this != src) {
        ((HashTabOfHE28b*)(this))->resizeHashTableForNewIndex(zero); // 0x0058ab70
        if (Pages != (StyledTextArray**)zero) {
            Count = zero;
        }
        if (src->Count != zero) {
            ((HashTabOfHE28b*)(this))->resizeHashTableForNewIndex(src->Count); // 0x0058ab70
            if (Valid != zero && (index = 0, zero < src->Count)) {
                do {
                    StyledTextArray* srcLine = &src->Pages[index >> src->PageShift][src->PageMask & index];
                    int thisLow = PageMask & index;
                    StyledTextArray* destLine = &Pages[index >> PageShift][thisLow];
                    if (destLine != srcLine) {
                        StyledTextElement* firstElement = destLine->Elements.data;
                        delete[] (StyledTextElement_2d0*)firstElement;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
                        destLine->Elements.data = (StyledTextElement*)zero;
                        destLine->Elements.alloc = zero;
                        destLine->Elements.count = zero;
                        if (srcLine->Elements.count != zero) {
                            ((StyledTextArray_2d0*)(destLine))->resizeStyledTextArray(srcLine->Elements.count);   // 0x0058a2d0
                            if (destLine->Elements.data != (StyledTextElement*)zero && (elementIndex = 0, zero < srcLine->Elements.count)) {
                                do {
                                    StyledTextElement* s = &srcLine->Elements.data[elementIndex];
                                    StyledTextElement* d = &destLine->Elements.data[elementIndex];
                                    d->f0 = s->f0;
                                    d->f4 = s->f4;
                                    d->f8 = s->f8;
                                    d->fC = s->fC;
                                    d->f10 = s->f10;
                                    d->f14 = s->f14;                // 0x00576140
                                    d->f18 = s->f18;
                                    d->f1C = s->f1C;
                                    d->f20 = s->f20;
                                    d->f24 = s->f24;
                                    elementIndex++;
                                } while (elementIndex < srcLine->Elements.count);
                            }
                            destLine->Elements.count = srcLine->Elements.count;
                        }
                    }
                    index++;
                    destLine->f10 = srcLine->f10;
                    destLine->f14 = srcLine->f14;
                    destLine->f18 = srcLine->f18;
                } while (index < src->Count);
            }
            Count = src->Count;
        }
    }
    return this;
}
#pragma optimize("", on)
