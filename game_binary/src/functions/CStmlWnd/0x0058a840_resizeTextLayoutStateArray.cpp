// 0x0058a840 ArrayClass<T>::Assure for a text line's 0x28-byte elements (Mac names the pair for ArrayClass<SListWndLine>,
// 0x0057d260 / 0x0057d6c0; no source names this element type), on the stand-in StyledTextArray_a840::resizeTextLayoutStateArray:
// when n is past the allocated count, grows the array to n * 2 + 8 elements, copying the first count, and frees the old ones; when new
// fails, the array is emptied and marked invalid; AddTextPieceToLine 0x00581250 adds a piece's element with it
// Source shape: the element's first eight bytes are one __int64 member, as 0x0058a2d0's element
extern "C" int g_ctx_pad_resizeTextLayoutStateArray(int a, int b) { return a * b + 1; }   // 0x0058a840; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)
extern "C" {
}
#pragma optimize("t", on)
#include "CXStr.h"
struct CXStr_a840 {
    int* rep;
    CXStr_a840& operator=(const CXStr_a840& o) { ((CXStr*)this)->operator=(*(CXStr*)&(o)); return *this; } // 0x00576140
};
struct StyledTextElement_2d0 {
    __int64 field0;     // offsets 0,4 (one member)
    int field8, fieldC, field10;
    CXStr_a840 cxstr;   // offset 0x14
    int field18, field1C, field20, field24;
    StyledTextElement_2d0();
    ~StyledTextElement_2d0();
};
// Left on purpose: StyledTextArray_a840 carries this function's link name (?resizeTextLayoutStateArray@StyledTextArray_a840@@QAEXH@Z, name_va.txt); the
// function is ArrayClass<T>::Assure for STextLine's 0x28-byte elements (StyledTextElement_2d0, the name their dtor 0x00584200 carries). That
// element class has no definition in include/ (CStmlWnd.h forward-declares only STextLine and STable), so ArrayClass.h's member cannot be
// instantiated for it.
struct StyledTextArray_a840 {
    StyledTextElement_2d0* data;
    int count;
    int alloc;
    char flag;
    void resizeTextLayoutStateArray(int n);   // 0x0058a840
};
void StyledTextArray_a840::resizeTextLayoutStateArray(int n)   // 0x0058a840
{
    if (n != 0 && (n > this->alloc || this->data == 0)) {
        StyledTextElement_2d0* newData = new StyledTextElement_2d0[n * 2 + 8];
        if (newData != 0) {
            if (this->data != 0 && this->count > 0) {
                int i = 0;
                do {
                    newData[i] = this->data[i];
                    i++;
                } while (i < this->count);
            }
            StyledTextElement_2d0* firstElement = this->data;
            delete[] firstElement;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
            this->data = newData;
            this->alloc = n * 2 + 8;
        } else {
            StyledTextElement_2d0* oldData = this->data;
            delete[] oldData;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
            this->data = 0;
            this->alloc = 0;
            this->flag = 0;
        }
    }
}
#pragma optimize("", on)
