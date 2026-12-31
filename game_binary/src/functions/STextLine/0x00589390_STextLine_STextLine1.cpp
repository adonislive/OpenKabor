// Left on purpose: the definer's declaration -- 0x0058a2d0, the line array's resize (ArrayClass<StyledTextElement>), is defined
// on StyledTextArray_2d0 under that link name (name_va.txt; CStmlWnd/0x0058a2d0), so the call goes through it.
struct StyledTextArray_2d0 { void resizeStyledTextArray(int newCount); };   // 0x0058a2d0; definer's declaration (?resizeStyledTextArray@StyledTextArray_2d0@@QAEXH@Z)
// 0x00589390 StyledTextArray::CopyFrom, the stand-in for ArrayClass<StyledTextElement>'s copy (a text line's elements; the file names
// STextLine's copy): empties the array, sizes it to the source's count (0x0058a2d0) and copies each 0x28-byte element (its text by
// CXStr::operator= 0x00576140); returns the array


#include "CXStr.h"
struct CXStr_op {
};

struct StyledTextElement {
    int f0; int f4; int f8; int fC; int f10;
    CXStr_op f14;
    int f18; int f1C; int f20; int f24;
};

// Left on purpose: the definer -- 0x00589390, the line array's copy (ArrayClass<StyledTextElement>'s copy ctor; ArrayClass.h
// declares none, and on ArrayClass.h's ArrayClass the caller DrawInRect 0x005862d0 is 1648 bytes, not 1664, measured there), defined
// here on StyledTextArray under that link name (?CopyFrom@StyledTextArray@@QAEPAXPAU1@@Z, name_va.txt), which the line copies call.
struct StyledTextArray {
    StyledTextElement* data;  // f0
    int count;                // f4
    int alloc;                // f8
    void resize(int newSize);  // 0x0058a2d0
    void* CopyFrom(StyledTextArray* source);   // 0x00589390
};

#pragma optimize("t", on)
void* StyledTextArray::CopyFrom(StyledTextArray* source)   // 0x00589390
{
    int zero = 0;
    this->data = (StyledTextElement*)zero;
    this->count = zero;
    this->alloc = zero;

    if (source->count != zero) {
        ((StyledTextArray_2d0*)(this))->resizeStyledTextArray(source->count);   // 0x0058a2d0
        if (this->data != (StyledTextElement*)zero) {
            int i = zero;
            if (source->count > zero) {
                do {
                    StyledTextElement* src = &source->data[i];
                    StyledTextElement* dst = &this->data[i];
                    dst->f0 = src->f0;
                    dst->f4 = src->f4;
                    dst->f8 = src->f8;
                    dst->fC = src->fC;
                    dst->f10 = src->f10;
                    ((CXStr*)(&dst->f14))->operator=(*(CXStr*)((int)&src->f14)); // 0x00576140
                    dst->f18 = src->f18;
                    dst->f1C = src->f1C;
                    dst->f20 = src->f20;
                    dst->f24 = src->f24;
                    i++;
                } while (i < source->count);
            }
        }
        this->count = source->count;
    }
    return this;
}
#pragma optimize("", on)
