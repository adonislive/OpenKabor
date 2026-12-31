#include "CListWnd.h"
#pragma optimize("t", on)

#include "CXStr.h"
#include "SListWndColumn.h"   // the slot (Columns' element)

struct ColProps_t {   // SListWndColumn (SListWndColumn.h's names) under 0x0057a1a0's fold name, see the label below
    int Width;
    int MinWidth;
    CXStr Text;     // +0x08
    int Unknown0C;     // +0x0C
    int Flags;
    int Unknown14;
    int HeaderTexture;
    int SortTexture;
    int Unknown20;
    ColProps_t(CXStr t, int a, int b, int c, int d, int e, int f);
};

// Left on purpose: the definer's declaration -- 0x0057d9e0, the column-array resize (ArrayClass<SListWndColumn>), is still defined on ArrayClass_StmlElement_57d9e0 under that link name (name_va.txt; CListWnd/0x0057d9e0), so the call goes through it.
struct ArrayClass_StmlElement_57d9e0 {   // the definer's declaration (?resizeArrayBuffer@ArrayClass_StmlElement_57d9e0@@QAEXH@Z, 0x0057d9e0)
    void resizeArrayBuffer(int n);   // 0x0057d9e0
};


// 0x0057a070 CListWnd::AddColumn (MMOBUGS CListWnd__AddColumn1, Mac AddColumn(CXStr, CTextureAnimation*, int, unsigned int, unsigned int,
// CTextureAnimation*, CTextureAnimation*)): appends a column built from the arguments (0x0057a1a0) and returns its index
int CListWnd::AddColumn(CXStr text, CTextureAnimation* a, int b, unsigned int c, unsigned int d, CTextureAnimation* e, CTextureAnimation* f)   // 0x0057a070
{
    ColProps_t local(text, b, (int)a, c, d, (int)e, (int)f);   // 0x0057a1a0; the textures as ints, as the column keeps them

    // Left on purpose (measured): the column is built with ColProps_t's ctor, 0x0057a1a0 under its fold name (on
    // SListWndColumn.h's CXStr member that ctor is 160 bytes instead of 112, see its file), and the local's unwind uses
    // ~ColProps_t (dedefine.txt redirects it); the new column in Columns is copied from it field by field.
    ArrayClass<SListWndColumn>* cols = &Columns;
    int oldCount = cols->count;
    if (oldCount >= 0) {
        int newCount = oldCount + 1;
        ((ArrayClass_StmlElement_57d9e0*)cols)->resizeArrayBuffer(newCount);   // 0x0057d9e0
        if (cols->data) {
            cols->count = newCount;
        }
        if (cols->data) {
            SListWndColumn* slot = &cols->data[oldCount];
            slot->Width = local.Width;
            slot->MinWidth = local.MinWidth;
            slot->Text = local.Text;
            slot->Unknown0C = local.Unknown0C;
            slot->Flags = local.Flags;
            slot->Unknown14 = local.Unknown14;
            slot->HeaderTexture = local.HeaderTexture;
            slot->SortTexture = local.SortTexture;
            slot->Unknown20 = local.Unknown20;
        }
    }
    int finalCount = Columns.count;
    return finalCount - 1;
}
