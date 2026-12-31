
// 0x0059ad30 CTAFrameDraw's copy constructor (MMOBUGS EQClasses.h:4434 CTAFrameDraw(const CTAFrameDraw&)), on the stand-ins
// CopyStruct2_t::CopyFrom and CS2Throw::CS2Throw (see the note below): copies the name (one more reference to its string), the 13
// pieces and the four overlaps; returns this

#include "Interlocked.h"

struct Inner_ad30 { int data[13]; };

// Left on purpose (measured; replaces a note): 0x0059ad30 is CTAFrameDraw's copy ctor (CopyStruct2_t and
// CS2Throw are CTAFrameDraw, 0x48 bytes: Name, the 13 Pieces as Inner_ad30, the four Overlap* fields), under two fold names:
// the file's own CopyStruct2_t::CopyFrom and CS2Throw's copy ctor, which CXWndDrawTemplate's copy constructor 0x0059aad0 constructs with
// (CS2Throw at +0x25C there is CXWndDrawTemplate's Titlebar). Defined as CTAFrameDraw::CTAFrameDraw(const CTAFrameDraw&) it has
// to be declared in CTAFrameDraw.h, and declared there out of line it changes CSidlManager 0x00599c60 and 0x00599eb0, which copy
// a CTAFrameDraw inline as eqgame does (with the declaration alone the link has one unresolved ??0CTAFrameDraw, from those two
// objects). So it keeps the stand-ins.
struct CopyStruct2_t {
    int* rep;           // +0x00
    Inner_ad30 middle;  // +0x04 to +0x37 (52 bytes, 13 DWORDs)
    int f38;            // +0x38
    int f3c;            // +0x3C
    int f40;            // +0x40
    int f44;            // +0x44
    void* CopyFrom(CopyStruct2_t* src);   // 0x0059ad30
};

#pragma optimize("t", on)
void* CopyStruct2_t::CopyFrom(CopyStruct2_t* src)   // 0x0059ad30
{
    int* p = src->rep;
    if (p) {
        int lockResult;
        int* volatile vp = p;
        INTERLOCKED_INCREMENT(vp, lockResult);
    }
    rep = src->rep;
    middle = src->middle;
    f38 = src->f38;
    f3c = src->f3c;
    f40 = src->f40;
    f44 = src->f44;
    return this;
}

// The copy as CS2Throw's copy constructor, which CXWndDrawTemplate's copy constructor 0x0059aad0 constructs with -- the same code
// (returns this); fold line
struct CS2Throw {
    int* rep;
    Inner_ad30 middle;
    int f38;
    int f3c;
    int f40;
    int f44;
    CS2Throw(const CS2Throw& src);
};
CS2Throw::CS2Throw(const CS2Throw& src)
{
    int* p = src.rep;
    if (p) {
        int lockResult;
        int* volatile vp = p;
        INTERLOCKED_INCREMENT(vp, lockResult);
    }
    rep = src.rep;
    middle = src.middle;
    f38 = src.f38;
    f3c = src.f3c;
    f40 = src.f40;
    f44 = src.f44;
}
