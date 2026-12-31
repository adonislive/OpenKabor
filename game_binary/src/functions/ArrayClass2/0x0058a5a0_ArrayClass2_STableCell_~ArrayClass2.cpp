// Left on purpose: ArrayClass2<STableCell>::~ArrayClass2 (this file's name), still defined on the file-local stand-in(s) below
// under the link name name_va.txt / ui_members.txt give it, which its callers also declare. STableCell has no class definition in
// include/ (CStmlWnd.h forward-declares only STextLine and STable), so ArrayClass2.h's member cannot be instantiated for it yet.
// 0x0058a5a0 ArrayClass2<STableCell>::~ArrayClass2 (ArrayClass2.h's, Reset inline), on the stand-in HT_5ab670::~HT_5ab670: a table
// row's cells are freed: each page's delete[] (STableCell's destructor 0x005898e0 for each cell), then the page table; ParseSTMLTable
// 0x00584540 calls it

#pragma optimize("gty", on)

#include "ArrayClass2.h"
struct stub_destroyStyledTextElementsArray { char pad[0x1c]; ~stub_destroyStyledTextElementsArray(); };   // the 0x1c-byte text line: destructor 0x00589460
struct HT44 {   // the table cell (STableCell, 0x2c): its lines, then four ints; destructor 0x005898e0 (??1HT44@@QAE@XZ), constructor 0x0058ae90
    ArrayClass2<stub_destroyStyledTextElementsArray> Lines;   // +0x00
    int field_1c;                                             // +0x1c
    int field_20;
    int field_24;
    int field_28;
    ~HT44();
};
// 0x005898e0's body inline here, its out-of-line copy made where written ("t" as the
// definer); the ordinary definer ArrayClass2/0x005898e0 retired
// Left on purpose: defined on the file-local stand-in -- see the note at the top.
inline HT44::~HT44()   // 0x005898e0
{
    // Lines' ~ArrayClass2 (Reset) runs inline here: ??_M 0x005c64b0 + ~stub_destroyStyledTextElementsArray 0x00589460 + operator delete 0x005c63b3
}

struct HT_5ab670 {   // 0x0058a5a0: the 0x1c-byte element's destructor -- the class the new[] in 0x005899c0 uses (??1HT_5ab670@@QAE@XZ)
    int  PageSize;    // +0x00 (ArrayClass2.h's field names)
    int  PageMask;    // +0x04
    int  PageShift;   // +0x08
    HT44** Pages;     // +0x0c
    int  Count;       // +0x10
    int  PageCount;   // +0x14
    bool Valid;       // +0x18

    ~HT_5ab670();
};

// 0x0058a5a0
HT_5ab670::~HT_5ab670()   // 0x0058a5a0 (was void TextLayoutData2::g_0x0058a5a0())
{
    int i;

    for (i = 0; i < this->PageCount; i++) {
        HT44* arr = this->Pages[i];
        delete[] arr;   // ??_M 0x005c64b0 + ~HT44 0x005898e0 + operator delete 0x005c63b3
    }

    ::operator delete(this->Pages);  // 0x005c63b3
    this->Pages = 0;
    this->PageCount = 0;
    this->Count = 0;
}
