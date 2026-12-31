#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0059aa10 DisplayProps::DisplayProps, CScrollbarTemplate's default constructor out of line (see the note below): the name and
// both buttons empty, the thumb an unnamed frame draw (CTAFrameDraw(CXStr) 0x005a4e20 with the empty string), the middle texture
// invalid and unnamed, its slot and the tint -1
#pragma optimize("t", on)

struct DisplayProps;
#include "CTAFrameDraw.h"   // the definer's class (ctor 0x005a4e20); was a local copy (the real header, object-equal)
extern "C" const char g_0x0062ffe0[];

// 0x2c-byte member led by a string rep; eqgame's unwind entries 1 / 2 destroy the two at +0x04 / +0x30 with 0x00570af0 (frees the rep at +0)
struct StrArr_aa10 {
    int leadrep;
    int rest[10];
    StrArr_aa10() {
        int z = 0;
        leadrep = z;
        rest[0] = z; rest[1] = z; rest[2] = z; rest[3] = z; rest[4] = z;
        rest[5] = z; rest[6] = z; rest[7] = z; rest[8] = z; rest[9] = z;
    }
    ~StrArr_aa10() { if (leadrep) ((CXStr*)&leadrep)->FreeRep(leadrep); leadrep = 0; }   // the original's unwind states 1 / 2 run 0x00570af0, this same code (fold line in compiler_generated.txt)
};

struct BPair_aa10 { int MiddleTextureSlot; int MiddleTint; };   // +0xb4 Middle.TextureSlot, +0xb8 MiddleTint

// Left on purpose (measured; replaces a note): 0x0059aa10 is CScrollbarTemplate's default ctor, out of
// line (DisplayProps is CScrollbarTemplate, its members named as in CScrollbarTemplate.h; StrArr_aa10 is CButtonDrawTemplate in
// its inline zeroing form, its dtor the fold at 0x00570af0; BPair_aa10 is Middle's TextureSlot with MiddleTint). The local
// CScrollbarTemplate in CSidlManager 0x0059a5a0 calls it under this link name, ??0DisplayProps@@QAE@XZ (name_va.txt).
// CScrollbarTemplate.h's default ctor is the inline form 0x00599eb0 builds with, and its body differs: made out of line it is
// 0xA0 bytes and calls CButtonDrawTemplate's ctor 0x00570ac0 for the two buttons, where this one is 0xC0 bytes and zeroes them
// inline. One class cannot have both default ctors, so this one keeps its own name.
struct DisplayProps {
    CXStr Name;               // +0x00  eqgame's unwind entry 0 destroys it
    StrArr_aa10 UpButton;     // +0x04
    StrArr_aa10 DownButton;   // +0x30
    CTAFrameDraw Thumb;       // +0x5c
    char MiddleValid; char pad_a5[3];   // +0xa4 Middle
    int MiddleName;           // +0xa8  (the CXStr's rep)
    int MiddleWidth;          // +0xac
    int MiddleHeight;         // +0xb0
    BPair_aa10 bpair;         // +0xb4 / +0xb8 (were f_b4 / f_b8)
    DisplayProps();
};

// 0x0059aa10 (was the stand-in DisplayProps::Initialize() with three empty EH guards)
DisplayProps::DisplayProps()
    : Thumb(g_0x0062ffe0)
{
    int z = 0;               // body as the inline copy SubB::SubB() in 0x00570880
    int neg = -1;
    MiddleName = z;
    MiddleValid = (char)z;
    BPair_aa10* pair = &bpair;   // local pointer to the member: store-group boundary (as tp = &tail in 0x005959b0)
    pair->MiddleTextureSlot = neg;
    pair->MiddleTint = neg;
}
#pragma optimize("", on)
