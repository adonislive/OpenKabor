#include "CStmlWnd.h"
#include <ctype.h>  // isspace (the real C runtime header)

// 0x00584130 CStmlWnd::IsCharacterNotASpaceAndNotNULL (MMOBUGS static bool IsCharacterNotASpaceAndNotNULL(unsigned short); Mac IsCharacterNotASpaceAndNotNULL(wchar_t))
// Left on purpose (measured): the int return. As MMOBUGS's bool this function is 38 bytes, not the
// binary's 41 (mov al, 1 / xor al, al where the binary has mov eax, 1 / xor eax, eax).
#pragma optimize("t", on)
int CStmlWnd::IsCharacterNotASpaceAndNotNULL(unsigned short character) {   // 0x00584130
    unsigned short charCode = character;
    if (isspace(charCode) != 0)  // 0x005c85cc
        goto ret0;
    if (charCode != 0)
        return 1;
ret0:
    return 0;
}
#pragma optimize("s", on)

// Link-steering item, NOT recovered source: eqgame's run after
// this function starts with ~Layout 0x00584160 (ParseSTML 0x005826a0's local aggregate; code placed by /ORDER today, its EH data
// late with 0x005826a0's object). Layout and its members as 0x005826a0 declares them; the helper is never called (/OPT:REF drops
// it); at inline_depth(0) the explicit dtor stays a call, so VC6 makes ~Layout out of line here ("t" with frame-pointer omission,
// as 0x00584160). With 0x005826a0's copy de-defined, this object's copy and its EH data are the only ones.
#include "CXStr.h"
#pragma optimize("t", on)
class CTextureFont;
struct StyledTextElement_2d0 {   // the 0x28-byte element: dtor 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ)
    char pad[0x28];
    ~StyledTextElement_2d0();
};
#include "ArrayClass.h"
struct STextLine_l {                   // Layout +0x14, 0x28 bytes (its unwind calls 0x00584200)
    CTextureFont* font;                // 0x14
    int          pad18[4];             // 0x18..0x24
    CXStr        line;                 // 0x28
    int          pad2c[4];             // 0x2c..0x38
};
struct Layout {
    ~Layout() {}                       // 0x00584160
    int          lineHeight;           // 0x00
    unsigned int curWidth;             // 0x04
    int          f08;                  // 0x08
    int          f0c;                  // 0x0c
    unsigned int maxWidth;             // 0x10
    STextLine_l  tl;                   // 0x14..0x3c
    ArrayClass<StyledTextElement_2d0> arr;   // 0x3c  the line's elements
    int          f4c;                  // 0x4c
    int          f50;                  // 0x50
    int          f54;                  // 0x54
    int          f58;                  // 0x58
};
#pragma inline_depth(0)
void tu_context_00584130_1(Layout* p) { p->Layout::~Layout(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
// Link-steering item, NOT recovered source (owner helper of the de-define row 0x005841e0, a 16-name fold group;
// with the de-define every other name resolves to this one): next in eqgame's run is ~SLinkInfo (the 0x10-byte element: its
// CXStr at +8). The helper is never called (/OPT:REF drops it); at inline_depth(0) the explicit dtor stays a call.
struct SLinkInfo {   // the 0x10-byte element: destructor 0x005841e0 (??1SLinkInfo@@QAE@XZ)
    char pad[8];
    CXStr str;           // +8
    int f0c;             // +0xc
    ~SLinkInfo() {}  // 0x005841e0
};
#pragma inline_depth(0)
void tu_context_00584130_2(SLinkInfo* p) { p->SLinkInfo::~SLinkInfo(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
#pragma optimize("s", on)

// Link-steering item, NOT recovered source: eqgame's 0x00584200 (two functions
// after this file's) is kept from another CStmlWnd object (class B1: ParseSTML 0x005826a0 / the other emitters need the body). The
// same code under a name of its own makes this object emit an identical pick-any copy here; the identical-code fold keeps one (the
// final OBJECT_FIRST re-tune decides). The pointer makes VC6 emit the copy; /OPT:REF drops it.
#pragma optimize("t", on)
struct dtor_StyledTextElement_2d0_key {   // 0x00584200's code (0x005826a0's ~StyledTextElement_2d0: the CXStr at +0x14)
    char pad[0x28];
    void key();
};
inline void dtor_StyledTextElement_2d0_key::key()
{
    int* rep = (int*)((char*)this + 0x14);
    if (*rep) {
        ((CXStr*)rep)->FreeRep(*rep);
    }
    *rep = 0;
}
__declspec(selectany) void (dtor_StyledTextElement_2d0_key::*dtor_StyledTextElement_2d0_key_ref)() = &dtor_StyledTextElement_2d0_key::key;
#pragma optimize("s", on)
