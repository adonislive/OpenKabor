#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00589440 AE1_t::InitTextLine, the stand-in for STextLine::STextLine() (MMOBUGS STextLine()): its elements' array cleared (ArrayClass's
// constructor); returns the line. HE28b's and SListWndLine's constructors fold on it (below).
#include "ArrayClass.h"
struct StyledTextElement_2d0;   // the 0x28-byte element (defined below)
struct AE1_t {   // the text line (STextLine) under the definer's link name (?InitTextLine@AE1_t@@): its elements' array
    ArrayClass<StyledTextElement_2d0> Elements;   // +0x00
    AE1_t* InitTextLine();   // 0x00589440
};
AE1_t* AE1_t::InitTextLine()   // 0x00589440
{
    int zero = 0;
    Elements.data = (StyledTextElement_2d0*)zero;
    Elements.count = zero;
    Elements.alloc = zero;
    Elements.flag = 1;
    return this;
}

// The same element init as the ctor STextLine Assure 0x0058ab70 constructs with (HE28b) -- fold line
struct HE28b {   // the text line (STextLine) under the fold name ??0HE28b: its elements' array, which ArrayClass's ctor clears
    ArrayClass<StyledTextElement_2d0> Elements;   // +0x00
    HE28b();
};
HE28b::HE28b()
{
}

// the same element init under CListWnd's name, the line ctor ArrayClass<SListWndLine>::AssureExact 0x0057d260
// constructs with (??0SListWndLine) -- fold line; was defined in 0x0057d260 under /Os (a second copy that never folded)
// Left on purpose: a local SListWndLine with SListWndLine.h's fields: this copy declares the line's ctor under 0x00589440's fold name (??0SListWndLine@@QAE@XZ);
// the files that build, copy or destroy lines and columns differ in which of their compiler-generated members they emit or only declare (compiler_generated.txt 0x00579760 / 0x00589440 / 0x005841e0, dedefine.txt rows 63-64, 129-131), which SListWndLine.h / SListWndColumn.h (no ctor, dtor or copy declared) cannot express per file.
class SListWndCell;
struct SListWndLine {
    ArrayClass<SListWndCell> Cells;   // +0x00 (SListWndLine.h's fields; ArrayClass's ctor clears it)
    unsigned int  Data;               // +0x10
    int           Height;             // +0x14
    unsigned char Selected;           // +0x18
    unsigned char Enabled;            // +0x19
    char          pad1A[2];           // +0x1A
    SListWndLine();
};
SListWndLine::SListWndLine()
{
}
// Link-steering item, NOT recovered source: eqgame's run after
// this file's functions holds ~STextLine (the 0x1c-byte line: its 0x28-byte elements' array, as 0x00582360 writes the body). The
// helper is never called (/OPT:REF drops it); at inline_depth(0) the explicit dtor stays a call, so VC6 makes ~STextLine out of
// line here under "t".
struct StyledTextElement_2d0 { char pad[0x28]; ~StyledTextElement_2d0(); };   // the 0x28-byte element: dtor 0x00584200
struct STextLine {   // the 0x1c-byte line: dtor 0x00589460
    ArrayClass<StyledTextElement_2d0> Elements;   // +0x00  its elements (0x28 each)
    int f10;                                      // +0x10
    int f14;                                      // +0x14
    int f18;                                      // +0x18
    ~STextLine();
};
inline STextLine::~STextLine()   // 0x00589460: Elements' ~ArrayClass inline
{
}
#pragma inline_depth(0)
void tu_context_00589440_1(STextLine* p) { p->STextLine::~STextLine(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
