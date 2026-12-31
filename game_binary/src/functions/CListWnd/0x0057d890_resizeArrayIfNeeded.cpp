// 0x0057d890 ListArray::resizeArrayIfNeeded, the stand-in for ArrayClass<SListWndCell>'s growth AddString 0x005797a0 calls: when
// requiredSize passes the capacity, makes the cell array requiredSize * 2 + 8 cells, copying the old cells, and frees the old one;
// on a failed allocation the array is emptied
// Source shape: the pad function first in the file keeps this function off the object's start, as in eqgame's file
extern "C" int g_ctx_pad_resizeArrayIfNeeded(int a, int b) { return a * b + 1; }   // 0x0057d890; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

// Left on purpose (measured): nothing here names the two declarations below, but deleting them swaps two reads
// in this function's code.
extern "C" void* crt_operator_new(unsigned int);   // 0x005c675d operator new
extern "C" void  crt_operator_delete(void*);      // 0x005c63b3 operator delete

#pragma optimize("t", on)

#include "CXStr.h"

struct SListWndCell {
    int   TextureAnimation;   // +0x00 (SListWndLine.h's names)
    CXStr Text;               // +0x04
    int   Color;              // +0x08
    SListWndCell();
    ~SListWndCell();
};

// 0x0057d240's body inline here (the element ctor new[] passes to the vector-ctor
// iterator), its out-of-line copy made where written ("t" as the definer); the ordinary definer CListWnd/0x0057d240 retired
inline SListWndCell::SListWndCell()   // 0x0057d240
{
    Color = -1;
    TextureAnimation = 0;
}

// Left on purpose: 0x0057d890, the cell-array growth AddString calls (ArrayClass<SListWndCell>), is defined here on the stand-in ListArray under the link name name_va.txt gives it: its callers use local
// SListWndLine / cell copies (their own operator=, ctor and dtor forms; see ArrayClass/0x0057d260), which ArrayClass.h's template cannot declare per file.
struct ListArray {
    SListWndCell* data;      // +0x00 (ArrayClass.h's fields)
    int           count;     // +0x04
    int           alloc;     // +0x08
    char          flag;      // +0x0C
    void resizeArrayIfNeeded(int requiredSize);
};

// 0x0057d890
void ListArray::resizeArrayIfNeeded(int requiredSize)
{
    if (requiredSize != 0 && (requiredSize > alloc || data == 0)) {
        int newCapacity = requiredSize * 2 + 8;
        SListWndCell* newElements = new SListWndCell[newCapacity];
        if (newElements != 0) {
            if (data != 0 && count > 0) {
                int i = 0;
                do {
                    SListWndCell* s = &data[i];
                    SListWndCell* dd = &newElements[i];
                    dd->TextureAnimation = s->TextureAnimation;
                    dd->Text = s->Text; // 0x00576140
                    dd->Color = s->Color;
                    i++;
                } while (i < count);
            }
            if (data != 0)
                delete[] data;
            data = newElements;
            alloc = newCapacity;
        } else {
            if (data != 0)
                delete[] data;
            data = 0;
            alloc = 0;
            flag = 0;
        }
    }
}

#pragma optimize("", on)
