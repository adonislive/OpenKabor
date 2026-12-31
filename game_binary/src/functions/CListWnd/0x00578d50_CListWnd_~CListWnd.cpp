// 0x00578d50 CListWnd::~CListWnd -- members destroyed in reverse order (the header's array / +0x158 forms), then ~CXWnd
#include "CListWnd.h"

// Left on purpose: local copies of SListWndLine.h and SListWndColumn.h with their field names: this copy declares ~SListWndLine (0x00579760) and ~SListWndColumn (0x005841e0) out of line, so the member arrays' destruction calls them;
// the files that build, copy or destroy lines and columns differ in which of their compiler-generated members they emit or only declare (compiler_generated.txt 0x00579760 / 0x00589440 / 0x005841e0, dedefine.txt rows 63-64, 129-131), which SListWndLine.h / SListWndColumn.h (no ctor, dtor or copy declared) cannot express per file.
class SListWndCell;
struct SListWndLine {   // SListWndLine.h's fields
    ArrayClass<SListWndCell> Cells;   // +0x00
    unsigned int  Data;               // +0x10
    int           Height;             // +0x14
    unsigned char Selected;           // +0x18
    unsigned char Enabled;            // +0x19
    char          pad1A[2];           // +0x1A
    ~SListWndLine();
};
struct SListWndColumn {   // SListWndColumn.h's fields
    int   Width;          // +0x00
    int   MinWidth;       // +0x04
    CXStr Text;           // +0x08
    int   Unknown0C;      // +0x0C
    int   Flags;          // +0x10
    int   Unknown14;      // +0x14
    int   HeaderTexture;  // +0x18
    int   SortTexture;    // +0x1C
    int   Unknown20;      // +0x20
    ~SListWndColumn();
};

#pragma optimize("t", on)
inline SListWndColumn::~SListWndColumn()   // = the element dtor 0x005841e0 (/Ot: defined after the pragma) -- fold line
{                                          // Text's ~CXStr runs inline here
}
// 0x00578d50
CListWnd::~CListWnd() {
}
#pragma optimize("", on)
