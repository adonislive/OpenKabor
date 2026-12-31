#include "CListWnd.h"
// 0x0057d540 SListWndLine_CLD::CopyFrom, the stand-in for SListWndLine's operator= (the file's name): unless it is the same line,
// frees the line's cells and copies the source's (ResizeItemArray 0x0057d0f0, then each cell); then Data, Height, Selected and
// Enabled; returns the line

struct SListWndCell {   // the 0xc-byte element: destructor 0x00579950 (??1SListWndCell@@QAE@XZ)
    char pad[0xc];
    ~SListWndCell();
};
#pragma optimize("t", on)

#include "CXStr.h"
class CXStr_stub_CL {
public:
    int rep;
};

// Left on purpose: SListWndLine's operator= (this file's name), defined on the stand-ins below under the link name
// name_va.txt / ui_members.txt give it (?CopyFrom@SListWndLine_CLD@@...). SListWndLine_CLD / SListWndCell_CLD have
// SListWndLine.h's layout and field names (Cells is ArrayClass.h's ArrayClass). AddLine 0x00579570 calls it under that name
// (three calls and a member-pointer union typed on SListWndLine_CLD), the cells' Assure 0x0057d0f0 is still the stand-in
// CListItemArray, and SListWndLine.h declares no operator=.
struct CListItemArray { void ResizeItemArray(int count); };   // a list line's cell array: the definer's declaration (?ResizeItemArray@CListItemArray@@QAEXH@Z, 0x0057d0f0)
struct SListWndCell_CLD {
    int           TextureAnimation;   // +0x00 (SListWndCell's names)
    CXStr_stub_CL Text;               // +0x04
    int           Color;              // +0x08
};
// Left on purpose: see the note above CListItemArray.
struct SListWndLine_CLD {
    ArrayClass<SListWndCell_CLD> Cells;   // +0x00 (SListWndLine.h's fields)
    unsigned int  Data;                   // +0x10
    int           Height;                 // +0x14
    unsigned char Selected;               // +0x18
    unsigned char Enabled;                // +0x19
    SListWndLine_CLD* CopyFrom(int* src);   // 0x0057d540
};
SListWndLine_CLD* SListWndLine_CLD::CopyFrom(int* sourceItem)   // 0x0057d540
{
    SListWndLine_CLD* src = (SListWndLine_CLD*)sourceItem;
    if (this != src) {
        SListWndCell_CLD* ptr = Cells.data;
        delete[] (SListWndCell*)ptr;   // ??_M 0x005c64b0 + ~SListWndCell 0x00579950 + operator delete 0x005c63b3
        Cells.data = 0;
        Cells.alloc = 0;
        Cells.count = 0;
        if (src->Cells.count != 0) {
            ((CListItemArray*)&Cells)->ResizeItemArray(src->Cells.count);   // 0x0057d0f0: the line's cells at +0
            if (Cells.data != 0) {
                int count = 0;
                if (src->Cells.count > 0) {
                    do {
                        SListWndCell_CLD* s = &src->Cells.data[count];
                        SListWndCell_CLD* d = &Cells.data[count];
                        d->TextureAnimation = s->TextureAnimation;
                        ((CXStr*)(&d->Text))->operator=(*(CXStr*)(&s->Text)); // 0x00576140
                        d->Color = s->Color;
                        count++;
                    } while (count < src->Cells.count);
                }
            }
            Cells.count = src->Cells.count;
        }
    }
    Data = src->Data;
    Height = src->Height;
    Selected = src->Selected;
    Enabled = src->Enabled;
    return this;
}

#pragma optimize("", on)
