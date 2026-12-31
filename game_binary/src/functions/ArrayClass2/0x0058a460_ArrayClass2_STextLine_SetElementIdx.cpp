// Left on purpose: ArrayClass2<STextLine>::SetElementIdx (this file's name), still defined on the file-local stand-in(s) below
// under the link name name_va.txt / ui_members.txt give it, which its callers also declare. STextLine has no class definition in
// include/ (CStmlWnd.h forward-declares only STextLine and STable), so ArrayClass2.h's member cannot be instantiated for it yet.
struct HashTabOfHE28b { void resizeHashTableForNewIndex(unsigned int newCapacity); };   // definer's declaration (?resizeHashTableForNewIndex@HashTabOfHE28b@@QAEXI@Z)
// Left on purpose: the definer's declaration -- 0x0058a2d0, the line array's resize (ArrayClass<StyledTextElement>), is defined
// on StyledTextArray_2d0 under that link name (name_va.txt; CStmlWnd/0x0058a2d0), so the call goes through it.
struct StyledTextArray_2d0 { void resizeStyledTextArray(int newCount); };   // 0x0058a2d0; definer's declaration (?resizeStyledTextArray@StyledTextArray_2d0@@QAEXH@Z)
// 0x0058a460 ArrayClass2<STextLine>::SetElementIdx (ArrayClass2.h's member), on the stand-in StyledHashTable::SetElementIdx: line
// index takes element (past the count: Assure 0x0058ab70 to index + 1, then the count; the line's copy inline: its elements by
// AssureExact 0x0058a2d0 and an element-by-element copy, then its three ints); AppendSTML 0x00587090 adds its lines with it
// Source shape: the element copy as STextLine's copy 0x00589390 writes it (&arr[i], the source element first, i++)

#pragma optimize("gty", on)

struct StyledTextElement_2d0 {   // the 0x28-byte element as the definer names it: its destructor is 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ)
    char pad[0x28];
    ~StyledTextElement_2d0();
};

#include "CXStr.h"

struct StyledTextElement {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    CXStr name;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
};

#include "ArrayClass.h"
struct StyledTextBucket {   // the text line (0x1C): its elements, then the line's three ints (as STextLine/0x00589f30)
    ArrayClass<StyledTextElement> Elements;   // +0x00  the line's elements (0x28 each)
    int f10;                                  // +0x10
    int f14;                                  // +0x14
    int f18;                                  // +0x18
};

// Left on purpose: see the note at the top of this file.
struct StyledHashTable {   // ArrayClass2<STextLine> (ArrayClass2.h's field names) under the definer's link name
    int   PageSize;                 // +0x00
    int   PageMask;                 // +0x04
    int   PageShift;                // +0x08
    StyledTextBucket** Pages;       // +0x0C
    int   Count;                    // +0x10
    int   PageCount;                // +0x14
    bool  Valid;                    // +0x18

    void SetElementIdx(int index, StyledTextBucket* element);   // 0x0058a460
};

void StyledHashTable::SetElementIdx(int index, StyledTextBucket* element)   // 0x0058a460
{
    if (index < 0) return;

    if (index >= Count) {
        ((HashTabOfHE28b*)(this))->resizeHashTableForNewIndex(index + 1); // 0x0058ab70
        if (Valid == 0) return;
        Count = index + 1;
    }

    if (Valid == 0) return;

    StyledTextBucket* bucket = &Pages[index >> PageShift][PageMask & index];

    if (bucket != element) {
        StyledTextElement* firstElement = bucket->Elements.data;
        delete[] (StyledTextElement_2d0*)firstElement;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
        bucket->Elements.data = 0;
        bucket->Elements.alloc = 0;
        bucket->Elements.count = 0;
        if (element->Elements.count != 0) {
            ((StyledTextArray_2d0*)(bucket))->resizeStyledTextArray(element->Elements.count);   // 0x0058a2d0
            if (bucket->Elements.data != 0) {
                int i = 0;
                if (element->Elements.count > 0) {
                    do {
                        StyledTextElement* src = &element->Elements.data[i];
                        StyledTextElement* dst = &bucket->Elements.data[i];
                        dst->field_00 = src->field_00;
                        dst->field_04 = src->field_04;
                        dst->field_08 = src->field_08;
                        dst->field_0c = src->field_0c;
                        dst->field_10 = src->field_10;
                        ((CXStr*)(&dst->name))->operator=(*(CXStr*)(&src->name)); // 0x00576140
                        dst->field_18 = src->field_18;
                        dst->field_1c = src->field_1c;
                        dst->field_20 = src->field_20;
                        dst->field_24 = src->field_24;
                        i++;
                    } while (i < element->Elements.count);
                }
            }
            bucket->Elements.count = element->Elements.count;
        }
    }
    bucket->f10 = element->f10;
    bucket->f14 = element->f14;
    bucket->f18 = element->f18;
}
