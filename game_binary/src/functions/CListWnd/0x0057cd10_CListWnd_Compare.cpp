// COMPILE_FLAGS: /O1
#include "CListWnd.h"
#pragma optimize("t", on)
// 0x0057cd10 CListWnd::Compare (Mac, MMOBUGS Compare(const SListWndLine&, const SListWndLine&) const; slot 70): compares two lines
// for the sort. The parent may answer (WndNotification, slot 33, CXWnd's 0x00575470; message 0xf, with the sort column, the two
// lines' texts in that column and their Data); otherwise the texts compare: 1, 0 or -1 as the first is greater, equal or less.
// 0 with no sort column.

extern "C" {
    void CopyFrom();      // 0x0057d510; copyListItem
}

#include "CXStr.h"

struct SListWndCell_S {
    int   TextureAnimation;   // +0x00 (SListWndCell's names)
    CXStr Text;               // +0x04
    int   Color;              // +0x08
    SListWndCell_S* CopyFrom(SListWndCell_S* src);   // 0x0057d510
};

// Left on purpose: a local copy of ArrayClass.h's template (its fields) with this function's own indexing (index >= 0 only, no upper bound); ArrayClass.h's operator[] checks both bounds.
template <class T>
struct ArrayClass_S {
    T* data;      // +0x00
    int count;    // +0x04
    int alloc;    // +0x08
    char flag;    // +0x0C
    T& operator[](int index) {
        if (index >= 0 && data != 0) {
            return data[index];
        }
        T* a = data;
        return *a;
    }
    const T& operator[](int index) const {   // the same, for Compare's const lines
        if (index >= 0 && data != 0) {
            return data[index];
        }
        T* a = data;
        return *a;
    }
};

// Left on purpose: a local SListWndLine with SListWndLine.h's field names: this copy declares the line's copy ctor (inlined here), its dtor out of line (the argument temp is unwind-tracked);
// the files that build, copy or destroy lines and columns differ in which of their compiler-generated members they emit or only declare (compiler_generated.txt 0x00579760 / 0x00589440 / 0x005841e0, dedefine.txt rows 63-64, 129-131), which SListWndLine.h / SListWndColumn.h (no ctor, dtor or copy declared) cannot express per file.
struct SListWndLine {
    ArrayClass_S<SListWndCell_S> Cells;   // +0x00 (SListWndLine.h's fields)
    unsigned int  Data;                   // +0x10
    int           Height;                 // +0x14
    unsigned char Selected;               // +0x18
    unsigned char Enabled;                // +0x19
    char          pad1A[2];               // +0x1A
    SListWndLine() {}
    __forceinline SListWndLine(const SListWndLine& current);  // real copy ctor, inlined in place
    ~SListWndLine();                       // declared only, so the argument temporary is tracked for unwinding
};


// Listener notification data for Compare.
struct SortInfo {
    int col;        // +0
    CXStr str1;   // +4
    int data1;         // +8
    CXStr str2;   // +0xc
    int data2;         // +0x10
    int result;     // +0x14
};




// 0x0057cd10
int CListWnd::Compare(const SListWndLine& item1, const SListWndLine& item2) const   // 0x0057cd10
{
    int col = SortColumn;
    if (col < 0)
        return 0;

    SortInfo info;
    info.col = col;
    info.data1 = item1.Data;
    info.data2 = item2.Data;

    int len = item1.Cells.count;
    col = SortColumn;
    if (col < len)
        info.str1 = item1.Cells[col].Text;

    int len2 = item2.Cells.count;
    int col2 = SortColumn;
    // left on purpose (measured): the second cell is indexed here by hand (the same test as ArrayClass_S's operator[]);
    // as item2.Cells[col2].Text (directly, or through a cell reference or pointer) the code differs, at the same size
    if (col2 < len2) {
        SListWndCell_S* c2v;
        CXStr* t2;
        if (col2 >= 0 && item2.Cells.data != 0) { c2v = &item2.Cells.data[col2]; t2 = &c2v->Text; }
        else t2 = &item2.Cells.data->Text;
        info.str2 = *t2;
    }

    info.result = (int)0xcdcdcdcd;
    if (ParentWnd == 0 || (ParentWnd->WndNotification((CXWnd*)this, 0xf, &info), info.result == (int)0xcdcdcdcd)) {   // slot 33 (CXWnd's 0x00575470); this as CXWnd* for its non-const parameter
        if (info.str1.operator>(info.str2) == 0 && (info.str1 == info.str2) == 0) {
            info.result = -1;
        } else {
            info.result = (info.str1.operator>(info.str2) != 0);
        }
    }

    return info.result;
}
