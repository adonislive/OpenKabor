// COMPILE_FLAGS: /O2
// Left on purpose: the definer's declaration -- 0x0057d0f0 / 0x0057d610, a line's cell-array resize and copy (ArrayClass<SListWndCell>), are still defined on CListItemArray under those link names (name_va.txt; CListWnd/0x0057d0f0, 0x0057d610), so the call goes through it.
struct CListItemArray { void ResizeItemArray(int count); CListItemArray* CopyListItems(int* sourceList); };   // 0x0057d610; 0x0057d0f0; a list line's cell array: the definers' declarations (?ResizeItemArray@CListItemArray@@QAEXH@Z, ?CopyListItems@CListItemArray@@QAEPAU1@PAH@Z)
// 0x0057cb00 CListWnd::Sort (Mac, MMOBUGS Sort(); slot 71): copies the lines, empties the list (no current row or column) and adds
// each line back with AddLine 0x00579570, which inserts it in sort order (Compare, slot 70, 0x0057cd10)
#include "CListWnd.h"
#pragma optimize("t", on)

extern "C" {
    void CopyListItems();      // 0x0057d610; CListItemArray_CopyListItems
    void CopyFrom();      // 0x0057d510; copyListItem
}

// C++ linkage (the calls may throw), so the array's destructor is unwound, as eqgame has it

struct CXStr_S {
    int rep;
    CXStr_S() : rep(0) {}
    void FreeRep(int oldRep);          // the old string's release, a member call
    ~CXStr_S() { if (rep) FreeRep(rep); rep = 0; }
};

class stub_copyitem {   // definer's declaration (0x0057d510_CListWnd_copyListItem.cpp: ?CopyFrom@stub_copyitem@@QAEPAV1@PAV1@@Z)
public:
    stub_copyitem* CopyFrom(stub_copyitem* src);   // 0x0057d510
};
struct SListWndCell_S {
    int     TextureAnimation;   // +0x00 (SListWndCell's names)
    CXStr_S Text;               // +0x04
    int     Color;              // +0x08
    SListWndCell_S* CopyFrom(const SListWndCell_S& src);   // 0x0057d510
};


// Left on purpose (measured): a local copy of ArrayClass<SListWndCell> (the cells of this file's SListWndLine) with its own inline
// copy ctor, which the line copy inlines here; on ArrayClass.h's ArrayClass (no copy ctor: the same copy written in the line's ctor) Sort compiles to 544 bytes instead of 528.
struct CellArray_S {
    SListWndCell_S* data;
    int count;
    int alloc;
    char flag;
    __forceinline CellArray_S(const CellArray_S& src);
    const SListWndCell_S& operator[](int i) const { return data[i]; }
    SListWndCell_S& operator[](int i) { return data[i]; }
};

// Left on purpose: a local SListWndLine with SListWndLine.h's field names: this copy declares the line's copy ctor (inlined here), its dtor out of line (the argument temp is unwind-tracked) and the copy 0x0057d610;
// the files that build, copy or destroy lines and columns differ in which of their compiler-generated members they emit or only declare (compiler_generated.txt 0x00579760 / 0x00589440 / 0x005841e0, dedefine.txt rows 63-64, 129-131), which SListWndLine.h / SListWndColumn.h (no ctor, dtor or copy declared) cannot express per file.
struct SListWndLine {
    CellArray_S Cells;
    unsigned int  Data;         // +0x10 (SListWndLine.h's fields)
    int           Height;       // +0x14
    unsigned char Selected;     // +0x18
    unsigned char Enabled;      // +0x19
    void CopyListItems(SListWndLine* src);   // 0x0057d610
    ~SListWndLine();                       // declared only, so the argument temporary is tracked for unwinding
    __forceinline SListWndLine(const SListWndLine& s) : Cells(s.Cells) {
        Data = s.Data;
        Height = s.Height;
        Selected = s.Selected;
        Enabled = s.Enabled;
    }
};

// Left on purpose (measured): TempArrayClass_S is a local copy of ArrayClass<SListWndLine> (CListWnd's Lines) for its inline copy ctor
// (ArrayClass.h has none) and its dtor. On ArrayClass<SListWndLine>, with the same copy written in Sort, the default ctor's flag = 1 store and
// ~ArrayClass's data test enter the code: still 528 bytes, but not eqgame's instructions.
struct TempArrayClass_S {
    SListWndLine* data;
    int count;
    int alloc;
    char flag;
    __forceinline TempArrayClass_S(const TempArrayClass_S& src);
    SListWndLine* GetLine(int i) const { return data + i; }
    int GetCount() const { return count; }
    SListWndLine* GetValueByIndex(int i) {
        if (i < count && i >= 0 && data != 0)
            return &data[i];
        return data;
    }
    ~TempArrayClass_S() {
        delete[] data;   // ??_M 0x005c64b0 + ~SListWndLine 0x00579760 + operator delete 0x005c63b3
        data = 0;
        alloc = 0;
        count = 0;
    }
};


// Left on purpose: the definer's declaration -- 0x0057d260, ArrayClass<SListWndLine>::AssureExact (Mac), is still defined on ArrayClass_SListWndLine under that link name (name_va.txt; ArrayClass/0x0057d260), so the call goes through it.
class ArrayClass_SListWndLine { public:
 void AssureExact(int newSize); };   // definer's declaration (?AssureExact@ArrayClass_SListWndLine@@QAEXH@Z)
__forceinline TempArrayClass_S::TempArrayClass_S(const TempArrayClass_S& src)
{
    data = 0;
    count = 0;
    alloc = 0;
    if (src.count != 0) {
        int i;
        ((ArrayClass_SListWndLine*)(this))->AssureExact(src.count); // 0x0057d260
        if (data != 0) {
            for (i = 0; i < src.count; i++) {
                SListWndLine* s = src.GetLine(i);
                SListWndLine* d = this->GetLine(i);
                ((CListItemArray*)(d))->CopyListItems((int*)(s));   // 0x0057d610
                d->Data = s->Data;
                d->Height = s->Height;
                d->Selected = s->Selected;
                d->Enabled = s->Enabled;
            }
        }
        count = src.count;
    }
}

__forceinline CellArray_S::CellArray_S(const CellArray_S& src)
{
    data = 0;
    count = 0;
    alloc = 0;
    if (src.count != 0) {
        ((CListItemArray*)this)->ResizeItemArray(src.count);   /* 0x0057d0f0 */   // 0x0057d0f0
        if (data != 0) {
            for (int j = 0; j < src.count; j++) {
                ((stub_copyitem*)&data[j])->CopyFrom((stub_copyitem*)&src.data[j]);   // 0x0057d510 (the definer's pointer form of the caller's reference; result unused)
            }
        }
        count = src.count;
    }
}

// 0x0057cb00
void CListWnd::Sort()
{
    int pc;
    TempArrayClass_S tempItemArray((*(TempArrayClass_S*)&Lines));   // Lines copied and reset through this file's TempArrayClass_S on purpose: its inline copy ctor and dtor are the element copies eqgame inlines here; ArrayClass.h has neither for SListWndLine, which CListWnd.h only forward-declares

    (*(TempArrayClass_S*)&Lines).~TempArrayClass_S();

    CurSel = -1;
    CurCol = -1;

    SListWndLine* current;
    for (pc = 0; pc < tempItemArray.GetCount(); pc++) {
        current = tempItemArray.GetValueByIndex(pc);
        AddLine(*current);
    }
}
