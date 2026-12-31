#include "CXStr.h"   // the shared CXStr (CXStr checklist item 12), before any optimize pragma
// 0x0057d0f0 CListItemArray::ResizeItemArray, the stand-in for ArrayClass<SListWndCell>'s resize (a list line's cell array): makes
// the array requiredSize cells when that is more than its count, copying the old cells, and frees the old one; on a failed
// allocation the array is emptied
// Source shape: each delete[] reads the array into a local first, as eqgame does


struct SListWndCell {   // the 0xc-byte element: the definer's destructor (??1SListWndCell@@QAE@XZ, 0x00579950)
    int   TextureAnimation;   // +0x00 (SListWndLine.h's names)
    CXStr Text;               // +0x04
    int   Color;              // +0x08
    ~SListWndCell();
};


#pragma optimize("t", on)   // moved above ListItem, so its inline ctor's copy (fed to the vector-ctor iterator) is the binary's "t" form at 0x0057d240

struct ListItem {
    int TextureAnimation;   // +0x00 (SListWndCell's names)
    CXStr Text;             // +0x04
    int Color;              // +0x08
    ListItem() {   // Text's own ctor zeroes its rep first -- the original 0x0057d240 stores +4, +8, +0 once each
        Color = -1;
        TextureAnimation = 0;
    }
    ~ListItem();
};

// 0x00579950's bodies inline here (both dtors are passed by address: delete[]'s ??_M and new[]'s
// vector-ctor iterator), their out-of-line copies made where written ("t" as the definer); the ordinary definer
// SListWndCell/0x00579950 retired
inline SListWndCell::~SListWndCell()   // 0x00579950
{
    // Text's ~CXStr runs inline here (0x00575dc0)
}
inline ListItem::~ListItem()   // 0x00579950 (the same element dtor: Text's ~CXStr)
{
}

// A list line's cell array (data, count, alloc, valid flag; 0xC-byte cells): the CListItemArray of 0x0057d260, 0x0057d610 and 0x0057d6c0
// Left on purpose: 0x0057d0f0, a line's cell-array resize (ArrayClass<SListWndCell>), is defined here on the stand-in CListItemArray under the link name name_va.txt gives it: its callers use local
// SListWndLine / cell copies (their own operator=, ctor and dtor forms; see ArrayClass/0x0057d260), which ArrayClass.h's template cannot declare per file.
class CListItemArray {
public:
    ListItem* data;   // +0x00 (ArrayClass.h's names)
    int count;        // +0x04
    int alloc;        // +0x08
    char flag;        // +0x0C

    void ResizeItemArray(int requiredSize);   // 0x0057d0f0
};

extern "C" void g_ctx_pad_CListWnd_ResizeItemArray(void) { }   // 0x0057d0f0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

void CListItemArray::ResizeItemArray(int requiredSize)   // 0x0057d0f0
{
    if (requiredSize != 0 && (requiredSize > count || data == 0)) {
        ListItem* newArr = new ListItem[requiredSize];
        if (newArr != 0) {
            if (data != 0) {
                for (int i = 0; i < count; i++) {
                    ListItem* src = &data[i];
                    newArr[i].TextureAnimation = src->TextureAnimation;
                    newArr[i].Text = src->Text;   // 0x00576140
                    newArr[i].Color = src->Color;
                }
            }
            ListItem* p = data;
            if (p != 0) {
                delete[] (SListWndCell*)p;   // ??_M 0x005c64b0 + ~SListWndCell 0x00579950 + operator delete 0x005c63b3 (was the spelled-out call with the C stand-in's address)
            }
            data = newArr;
            alloc = requiredSize;
        } else {
            ListItem* q = data;
            if (q != 0) {
                delete[] (SListWndCell*)q;   // as above
            }
            data = 0;
            alloc = 0;
            flag = 0;
        }
    }
}
#pragma optimize("", on)
