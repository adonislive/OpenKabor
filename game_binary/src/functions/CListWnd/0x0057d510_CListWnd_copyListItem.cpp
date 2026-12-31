// 0x0057d510 stub_copyitem::CopyFrom, the stand-in for SListWndCell's copy (its operator=): copies the icon, the text
// (CXStr::operator= 0x00576140) and the colour; returns the cell

#pragma optimize("t", on)

#include "CXStr.h"
// Link-steering item, NOT recovered source: eqgame's run
// before this function ends with ??_ESListWndCell, AFTER the two ~ArrayClass copies of 0x0057d260; 0x0057d260's main itself calls
// it, so that object always makes it first. Made here, BEFORE this file's main, it lands at eqgame's place (0x0057d260's copy
// de-defined). The helper is never called (/OPT:REF drops it); at inline_depth(0) under "t" its delete[] calls the ??_E.
struct SListWndCell { ~SListWndCell(); int TextureAnimation; CXStr Text; int Color; };   // the 0xc-byte cell (SListWndLine.h's fields): dtor 0x00579950 (??1SListWndCell@@QAE@XZ), declared only
#pragma inline_depth(0)
void tu_context_0057d510_1(SListWndCell* p) { delete[] p; }   // Link-steering item, NOT recovered source
#pragma inline_depth()
class CXStr_stub_CL {
public:
    int rep;
};
class stub_copyitem {
public:
    int           TextureAnimation;   // +0x00 (SListWndCell's names)
    CXStr_stub_CL Text;               // +0x04
    int           Color;              // +0x08
    stub_copyitem* CopyFrom(stub_copyitem* src);   // 0x0057d510
};
stub_copyitem* stub_copyitem::CopyFrom(stub_copyitem* src) {   // 0x0057d510
    TextureAnimation = src->TextureAnimation;
    ((CXStr*)(&Text))->operator=(*(CXStr*)(&src->Text)); // 0x00576140
    Color = src->Color;
    return this;
}

#pragma optimize("", on)
