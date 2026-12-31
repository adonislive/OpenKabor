#include "CListWnd.h"

// 0x0057d610 CListItemArray::CopyListItems, the stand-in for ArrayClass<SListWndCell>'s operator= (a list line's cell array): unless
// it is the same array, frees the cells and copies the source's (ResizeItemArray 0x0057d0f0, then each cell); returns the array

struct SListWndCell {   // the 0xc-byte element: destructor 0x00579950 (??1SListWndCell@@QAE@XZ)
    char pad[0xc];
    ~SListWndCell();
};
#pragma optimize("t", on)

#include "CXStr.h"
class CXStr_stub_LI {
public:
    int rep;
};

struct SListWndCell_LI {
    int           TextureAnimation;   // +0x00 (SListWndCell's names)
    CXStr_stub_LI Text;               // +0x04
    int           Color;              // +0x08
};

// Left on purpose: 0x0057d610, a line's cell-array copy (ArrayClass<SListWndCell>), is defined here on the stand-in CListItemArray under the link name name_va.txt gives it: its callers use local
// SListWndLine / cell copies (their own operator=, ctor and dtor forms; see ArrayClass/0x0057d260), which ArrayClass.h's template cannot declare per file.
struct CListItemArray {
    SListWndCell_LI* data;      // +0x00 (ArrayClass.h's fields)
    int count;                  // +0x04
    int alloc;                  // +0x08
    char flag;                  // +0x0C valid
    void ResizeItemArray(int count);   // 0x0057d0f0
    CListItemArray* CopyListItems(int* sourceList);   // 0x0057d610
};

CListItemArray* CListItemArray::CopyListItems(int* sourceList)   // 0x0057d610
{
    CListItemArray* src = (CListItemArray*)sourceList;
    if (this != src) {
        SListWndCell_LI* ptr = data;
        delete[] (SListWndCell*)ptr;   // ??_M 0x005c64b0 + ~SListWndCell 0x00579950 + operator delete 0x005c63b3
        data = 0;
        alloc = 0;
        count = 0;
        if (src->count != 0) {
            ResizeItemArray(src->count);   // 0x0057d0f0
            if (data != 0) {
                int i = 0;
                if (src->count > 0) {
                    do {
                        SListWndCell_LI* s = &src->data[i];
                        SListWndCell_LI* d = &data[i];
                        d->TextureAnimation = s->TextureAnimation;
                        ((CXStr*)(&d->Text))->operator=(*(CXStr*)(&s->Text)); // 0x00576140
                        d->Color = s->Color;
                        i++;
                    } while (i < src->count);
                }
            }
            count = src->count;
        }
    }
    return this;
}
