// 0x0057a1a0 SListWndColumn::SListWndColumn
// Left on purpose (measured): ColProps_t / StmlElement_57d9e0 are local copies of SListWndColumn (SListWndColumn.h's
// names) under the fold names the link uses for 0x0057a1a0 (name_va.txt, compiler_generated.txt). The text copy inlines the
// refcount increment (CXStr_cp's operator=); on SListWndColumn.h's CXStr member the ctor calls CXStr::operator= 0x00576140 and is
// 160 bytes instead of eqgame's 112.
#include "Interlocked.h"
#pragma optimize("t", on)

#include "CXStr.h"
struct CXStr_cp {
    int data;
    CXStr_cp& operator=(const CXStr_cp& o) {
        int d = o.data;
        if (d) {
            int zero;
            int* volatile vp = (int*)d;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        data = o.data;
        return *this;
    }
    ~CXStr_cp() {
        if (data) ((CXStr*)this)->FreeRep(data); // 0x00575dc0
    }
};

// Left on purpose: see the note at the top of this file.
struct ColProps_t {
    int Width;
    int MinWidth;
    CXStr_cp Text;
    int Unknown0C;
    int Flags;
    int Unknown14;
    int HeaderTexture;
    int SortTexture;
    int Unknown20;
    int InitColumn(CXStr_cp text, int a, int b, int c, int d, int e, int f);   // 0x0057a1a0
    ColProps_t(CXStr text, int a, int b, int c, int d, int e, int f);   // the same code as a ctor, the name AddColumn 0x0057a070 constructs with (fold line)
};

int ColProps_t::InitColumn(CXStr_cp text, int a, int b, int c, int d, int e, int f)   // 0x0057a1a0
{
    Width = a;
    MinWidth = 10;
    Text = text;
    Flags = c;
    Unknown14 = d;
    HeaderTexture = b;
    SortTexture = e;
    Unknown20 = f;
    return (int)this;
}
ColProps_t::ColProps_t(CXStr text, int a, int b, int c, int d, int e, int f)
{
    Width = a;
    MinWidth = 10;
    Text = *(CXStr_cp*)&text;
    Flags = c;
    Unknown14 = d;
    HeaderTexture = b;
    SortTexture = e;
    Unknown20 = f;
}
// The same ctor under resizeArrayBuffer 0x0057d9e0's element name (StmlElement_57d9e0, all-default arguments --
// its new[] passes the compiler's default-ctor closure, 0x0057db60) -- fold line
struct StmlElement_57d9e0 {
    int Width;
    int MinWidth;
    CXStr_cp Text;
    int Unknown0C;
    int Flags;
    int Unknown14;
    int HeaderTexture;
    int SortTexture;
    int Unknown20;
    StmlElement_57d9e0(CXStr text, int a, int b, int c, int d, int e, int f);
};
StmlElement_57d9e0::StmlElement_57d9e0(CXStr text, int a, int b, int c, int d, int e, int f)
{
    Width = a;
    MinWidth = 10;
    Text = *(CXStr_cp*)&text;
    Flags = c;
    Unknown14 = d;
    HeaderTexture = b;
    SortTexture = e;
    Unknown20 = f;
}
#pragma optimize("", on)
