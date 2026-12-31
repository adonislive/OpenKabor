// 0x0058a2d0 ArrayClass<T>::AssureExact for a text line's 0x28-byte elements (Mac names the pair for ArrayClass<SListWndLine>,
// 0x0057d260 / 0x0057d6c0; no source names this element type), on the stand-in StyledTextArray_2d0::resizeStyledTextArray: when
// newCount is past the count, grows the array to exactly newCount elements, copying the first count, and frees the old ones; when new
// fails, the array is emptied and marked invalid. AddNewTextLine 0x005812d0 and the text line copies (0x00589390, 0x00589f30,
// 0x0058a460, 0x0058a9c0) call it
// Source shape: the elements are copied by the element's compiler-made operator=, and the new-failed arm comes last, as eqgame

// Source shape: g_ctx_pad_resizeStyledTextArray, a small function before this one, keeps it off the start of its object, where
// eqgame's exception-frame exit is shared instead of copied (as CListWnd's 0x0057d9e0)
extern "C" int g_ctx_pad_resizeStyledTextArray(int a, int b) { return a * b + 1; }   // 0x0058a2d0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)


#pragma optimize("t", on)

#include "CXStr.h"
struct CXStr_2d0 {
    int* rep;
    CXStr_2d0& operator=(const CXStr_2d0& o) { ((CXStr*)this)->operator=(*(const CXStr*)&o); return *this; }   // 0x00576140
};

struct StyledTextElement_2d0 {
    __int64 f00;
    int f08, f0c, f10;
    CXStr_2d0 str;
    int f18, f1c, f20, f24;
    StyledTextElement_2d0();
    ~StyledTextElement_2d0();
};

// Left on purpose: the definer -- 0x0058a2d0, the line array's resize (ArrayClass<StyledTextElement> grown to newCount),
// defined here on StyledTextArray_2d0 under that link name (?resizeStyledTextArray@StyledTextArray_2d0@@QAEXH@Z, name_va.txt), which
// the line copies 0x00589390 / 0x00589f30 / 0x0058a460 / 0x0058a9c0 and AddNewTextLine 0x005812d0 call.
struct StyledTextArray_2d0 {
    StyledTextElement_2d0* data;
    int count;
    int alloc;
    char flag;

    void resizeStyledTextArray(int newCount);   // 0x0058a2d0
};

void StyledTextArray_2d0::resizeStyledTextArray(int newCount)   // 0x0058a2d0
{
    if (newCount != 0 && (newCount > this->count || this->data == 0)) {
        StyledTextElement_2d0* newArr = new StyledTextElement_2d0[newCount];

        if (newArr != 0) {
            if (this->data != 0 && this->count > 0) {
                int i = 0;
                do {
                    newArr[i] = this->data[i];
                    i++;
                } while (i < this->count);
            }
            StyledTextElement_2d0* old = this->data;
            delete[] old;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
            this->data = newArr;
            this->alloc = newCount;
        } else {
            StyledTextElement_2d0* old = this->data;
            delete[] old;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
            this->data = 0;
            this->alloc = 0;
            this->flag = 0;
        }
    }
}

// The element's constructor is 0x0058a450 (new[] passes it to the vector constructor iterator).

#pragma optimize("", on)
