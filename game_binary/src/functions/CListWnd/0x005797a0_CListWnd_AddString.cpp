class stub_copyitem { public:
 stub_copyitem* CopyFrom(stub_copyitem* src); };   // 0x0057d510; definer's declaration (?CopyFrom@stub_copyitem@@QAEPAV1@PAV1@@Z)
// Left on purpose: the definer's declaration -- 0x0057d890, the cell-array growth AddString calls (ArrayClass<SListWndCell>), is still defined under the link name ?resizeArrayIfNeeded@ListArray@@QAEXH@Z (name_va.txt; CListWnd/0x0057d890), so the call goes through it.
struct ListArray { void resizeArrayIfNeeded(int requiredSize); };   // definer's declaration (?resizeArrayIfNeeded@ListArray@@QAEXH@Z)
// 0x005797a0 CListWnd::AddString (Zeal's ListWnd::AddString, MMOBUGS, Mac AddString(CXStr, unsigned long, unsigned int, CTextureAnimation
// const*)): adds a line of one cell (str, color, icon) with data, enabled and unselected, and returns its row (AddLine 0x00579570)
// Source shape: AddLine 0x00579570 takes the line by value and its Cells array has a copy constructor, so the copy is built in the argument slot

#include "CListWnd.h"
// Left on purpose: the definer's declaration -- 0x0057d0f0 / 0x0057d610, a line's cell-array resize and copy (ArrayClass<SListWndCell>), are still defined on CListItemArray under those link names (name_va.txt; CListWnd/0x0057d0f0, 0x0057d610), so the call goes through it.
struct CListItemArray { void ResizeItemArray(int count); };   // a list line's cell array: the definer's declaration (?ResizeItemArray@CListItemArray@@QAEXH@Z, 0x0057d0f0)
extern "C" {
    void CopyFrom();   // 0x0057d510
}

// C++ linkage (the calls may throw), so the array's destructor is unwound, as eqgame has it

#pragma optimize("t", on)

#include "CXStr.h"
struct CXStr_AS {
    int rep;
    CXStr_AS() : rep(0) {}
    ~CXStr_AS() { if (rep) ((CXStr*)this)->FreeRep(rep); rep = 0; } // 0x00575dc0
};

struct SListWndCell_AS {
    int TextureAnimation;       // +0x00
    CXStr_AS Text;              // +0x04
    int Color;                  // +0x08
    SListWndCell_AS() : Color(-1) { TextureAnimation = 0; }
    SListWndCell_AS* CopyFrom(SListWndCell_AS* src);   // 0x0057d510
};

// ArrayClass<SListWndCell> with ArrayClass.h's field names and the inline copy ctor (see the note above struct SListWndLine)
struct ArrayClass_AS {
    SListWndCell_AS* data;      // +0
    int count;                  // +4
    int alloc;                  // +8
    char flag;                  // +0xc
    ArrayClass_AS() { flag = 1; data = 0; count = 0; alloc = 0; }
    ArrayClass_AS(const ArrayClass_AS& src)
    {
        data = 0;
        count = 0;
        alloc = 0;
        if (src.count != 0) {
            ((CListItemArray*)this)->ResizeItemArray(src.count);   // 0x0057d0f0
            if (data != 0) {
                int i = 0;
                if (src.count > 0) {
                    do {
                        ((stub_copyitem*)(&data[i]))->CopyFrom((stub_copyitem*)(&src.data[i]));   // 0x0057d510
                        i++;
                    } while (i < src.count);
                }
            }
            count = src.count;
        }
    }
    ~ArrayClass_AS()
    {
        if (data != 0)
            delete[] data;
        data = 0;
        alloc = 0;
        count = 0;
    }
};

// Left on purpose: a local SListWndLine with SListWndLine.h's field names: this copy carries its own Cells array type (ArrayClass_AS: ArrayClass.h's fields plus the inline copy ctor that builds AddLine's by-value argument; measured: on ArrayClass.h's ArrayClass<SListWndCell_AS>, which has no copy ctor, AddString's section is 0x150 bytes instead of 0x1B0); its implicit dtor copy is redirected onto AddLine's (dedefine.txt row 64);
// the files that build, copy or destroy lines and columns differ in which of their compiler-generated members they emit or only declare (compiler_generated.txt 0x00579760 / 0x00589440 / 0x005841e0, dedefine.txt rows 63-64, 129-131), which SListWndLine.h / SListWndColumn.h (no ctor, dtor or copy declared) cannot express per file.
struct SListWndLine {
    ArrayClass_AS Cells;        // +0 (16B)
    unsigned int  Data;         // +0x10 (SListWndLine.h's names)
    int           Height;       // +0x14
    unsigned char Selected;     // +0x18
    unsigned char Enabled;      // +0x19
};



// 0x005797a0
int CListWnd::AddString(CXStr str, unsigned long color, unsigned int data, const CTextureAnimation* icon)   // 0x005797a0
{
    SListWndLine line;
    SListWndCell_AS cell;

    ((CXStr*)&cell.Text)->operator=(str); // 0x00576140
    cell.Color = (int)color;
    cell.TextureAnimation = (int)icon;

    int n = line.Cells.count;
    if (n >= 0) {
        ((ListArray*)(&line.Cells))->resizeArrayIfNeeded(n + 1); // 0x0057d890
        if (line.Cells.data != 0) {
            line.Cells.count = n + 1;
            ((stub_copyitem*)(&line.Cells.data[n]))->CopyFrom((stub_copyitem*)(&cell));   // 0x0057d510
        }
    }

    line.Selected = 0;
    line.Data = data;
    line.Height = -1;
    line.Enabled = 1;

    return AddLine(line);
}

#pragma optimize("", on)
