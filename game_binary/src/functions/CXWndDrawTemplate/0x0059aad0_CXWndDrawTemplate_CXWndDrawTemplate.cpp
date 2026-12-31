// 0x0059aad0 CXWndDrawTemplate::CXWndDrawTemplate(const CXWndDrawTemplate&) (MMOBUGS EQClasses.h:5066): copies its members in
// order: the name, the background texture, both scrollbars, the three buttons, the border and the titlebar;
// CreateDrawTemplateFromParamWindowDrawTemplate 0x0059a5a0 returns its template with it
// Source shape: eqgame's copy has unwind states 0, 1, 2 and 7 only. The tracked members are the original's EH objects: idx0 Name,
// idx1 Background (+0x04), idx2 VScrollbar (+0x18), idx3 HScrollbar (+0xd4), idx4 CloseBox, idx5 MinimizeBox, idx6 TileBox, idx7
// Border; the members inside the wrappers are untracked. A state is written before each throwing member copy where it changes: 1
// before +0x1C (inside VScrollbar), 2 before +0xD8 (inside HScrollbar), 7 before Titlebar; the throw() copies coalesce
#include "Interlocked.h"

#pragma optimize("t", on)

// Refcounted smart pointer, inline AddRef, destructible (rep0,rep8)
struct RefPtr {
    int* p;
    RefPtr(const RefPtr& o) {
        int* q = o.p;
        if (q) { int z; int* volatile vp = q; INTERLOCKED_INCREMENT(vp, z); }
        p = o.p;
    }
    ~RefPtr();
};
// Same, NOT destructible (rep18, repD4)
struct RefPtrND {
    int* p;
    RefPtrND(const RefPtrND& o) {
        int* q = o.p;
        if (q) { int z; int* volatile vp = q; INTERLOCKED_INCREMENT(vp, z); }
        p = o.p;
    }
};
// rep8 + trailing ints bundled so scope-1 enter (state write) defers past the fields
struct Block8 {
    RefPtrND rep8;   // +0x00 (not tracked; the +0x04 wrapper W4_aad0 is)
    int f00c, f010, f014;  // +0x04..+0x0c
};

// CopyStruct 44 bytes -- THROWING, not tracked (s1C,s48,s74,sD8)
// Left on purpose (measured): CButtonDrawTemplate is a local copy in this copy ctor's EH model (the notes at the top).
// CButtonDrawTemplate.h includes CXStr.h, which clashes with this file's own nothrow CXStr below: on the real header the file does not
// compile ('CXStr' : 'class' type redefinition).
class CButtonDrawTemplate {   // was struct CSThrow: the definer's class (??0CButtonDrawTemplate@@QAE@ABV0@@Z, 0x0059a4c0)
 public:
    int* Name; int Normal, Pressed, Flyby, Disabled, PressedFlyby, NormalDecal, PressedDecal, FlybyDecal, DisabledDecal, PressedFlybyDecal;   // CButtonDrawTemplate.h's names (Name: its CXStr's rep)
    CButtonDrawTemplate(const CButtonDrawTemplate&) throw();   // 0x0059a4c0 (one name at all six sites)
    ~CButtonDrawTemplate();   // 0x00570af0 (s1BC / s1E8 unwind)
};

struct Inner_ad30 { int data[13]; };
// CopyStruct2 72 bytes -- THROWING, not tracked (s25C)
struct CS2Throw {
    int* rep; Inner_ad30 middle; int f38, f3c, f40, f44;
    CS2Throw(const CS2Throw&);            // 0x0059ad30
};

// TextureCell 20 bytes -- NOTHROW, NOT tracked (sBC)
struct TexNTND {
    int field0; int* rep; int field8, fieldC, field10;
    TexNTND(const TexNTND&) throw();      // 0x00595cf0
};

// CXStr -- NOTHROW, tracked (str190, str214)
// Left on purpose (measured): this file's own CXStr, with the members it uses named as CXStr.h; with CXStr.h in its place the object's first code section is 704 bytes, not 608.
class CXStr { public:
    int* rep;
    CXStr(const CXStr&) throw();      // 0x0040221d
    void FreeRep(int);                // 0x00575dc0 (CXStr.h's; for the unwind-only destructors below)
    // no destructor declared here: Block190 / Block214 release the rep in their own dtors, 0x00570af0's code
};

// Sub-block at 0x190: CXStr + 10 trailing ints. Compiler-generated copy reuses
// &src.str190 as base for the trailing-int reads ([base+4]..[base+0x28]).
struct Block190 {
    CXStr str;     // +0x00
    int f194, f198, f19c, f1a0, f1a4, f1a8, f1ac, f1b0, f1b4, f1b8;  // +0x04..+0x28
    ~Block190() { if (str.rep) str.FreeRep((int)str.rep); str.rep = 0; }   // = 0x00570af0 (/Ot, the CXStr-at-+0 dtor), unwind state 4
};

// Sub-block at 0x214: CXStr + data[13] (REP MOVSD) + 4 trailing ints.
struct Block214 {
    CXStr str;     // +0x00
    int data[13];    // +0x04 (REP MOVSD x13)
    int f24c, f250, f254, f258;  // +0x38..+0x44
    ~Block214() { if (str.rep) str.FreeRep((int)str.rep); str.rep = 0; }   // = 0x00570af0 (/Ot, the CXStr-at-+0 dtor), unwind state 7
};

// The original's EH objects are the members at +0x04 / +0x18 / +0xd4 (same layout as GameObject_t in 0x00570880:
// s1, subobj1, subobj2): eqgame's unwind entry 1 destroys +0x04 with 0x004043e4, entries 2 and 3 destroy +0x18 and +0xd4
// with 0x00570b10. Their parts are not tracked; each wrapper declares its destructor.
struct W4_aad0 {                 // +0x004..+0x018
    char          field_004;
    char          pad_005[3];
    Block8        block8;        // +0x008 (rep8 + f00c/010/014)
    W4_aad0(const W4_aad0& o) : field_004(o.field_004), block8(o.block8) {}   // pad_005 not copied (as the old mem-init)
    ~W4_aad0();
};
// the three unwind-only destructors get the original's code inline -> fold lines in compiler_generated.txt
// (/Os region: 0x00402247 and 0x004043e4 are the /Os forms; 0x00570af0 the /Ot form)
#pragma optimize("", on)
inline RefPtr::~RefPtr() { if (p) ((CXStr*)this)->FreeRep((int)p); p = 0; }   // = ~CXStr 0x00402247 (rep0, unwind state 0)
inline W4_aad0::~W4_aad0() { if (block8.rep8.p) ((CXStr*)&block8.rep8)->FreeRep((int)block8.rep8.p); block8.rep8.p = 0; }   // = 0x004043e4 (CUITextureInfo's dtor: the CXStr at +4; unwind state 1)
#pragma optimize("t", on)
// Left on purpose (measured): CScrollbarTemplate is a local copy in this copy ctor's EH model (the notes at the top).
// CScrollbarTemplate.h includes CXStr.h, which clashes with this file's own nothrow CXStr: on the real header the file does not
// compile ('CXStr' : 'class' type redefinition).
struct CScrollbarTemplate {      // 0xbc bytes (CScrollbarTemplate.h's member names): VScrollbar / HScrollbar below; members as raw storage, copied by explicit constructor calls (no EH sub-states)
    char Name[4];          // +0x00 RefPtrND
    char UpButton[0x2c];   // +0x04 CButtonDrawTemplate
    char DownButton[0x2c]; // +0x30 CButtonDrawTemplate
    char Thumb[0x48];      // +0x5C CS2Throw (CTAFrameDraw)
    char Middle[0x14];     // +0xA4 TexNTND (CUITextureInfo)
    int  MiddleTint;       // +0xB8
    CScrollbarTemplate(const CScrollbarTemplate& o) {
        ((RefPtrND*)Name)->RefPtrND::RefPtrND(*(const RefPtrND*)o.Name);
        ((CButtonDrawTemplate*)UpButton)->CButtonDrawTemplate::CButtonDrawTemplate(*(const CButtonDrawTemplate*)o.UpButton);
        ((CButtonDrawTemplate*)DownButton)->CButtonDrawTemplate::CButtonDrawTemplate(*(const CButtonDrawTemplate*)o.DownButton);
        ((CS2Throw*)Thumb)->CS2Throw::CS2Throw(*(const CS2Throw*)o.Thumb);
        ((TexNTND*)Middle)->TexNTND::TexNTND(*(const TexNTND*)o.Middle);
        MiddleTint = o.MiddleTint;
    }
    ~CScrollbarTemplate();       // 0x00570b10
};

// Left on purpose (measured): CXWndDrawTemplate is a local copy in this copy ctor's EH model (the notes at the top).
// CXWndDrawTemplate.h includes CXStr.h, which clashes with this file's own nothrow CXStr: on the real header the file does not
// compile ('CXStr' : 'class' type redefinition).
class CXWndDrawTemplate { public:   // the class whose copy constructor (this function, ??0CXWndDrawTemplate@@QAE@ABV0@@Z) 0x0059a5a0 returns its value with
    RefPtr        Name;          // +0x000 idx0 (CXWndDrawTemplate.h's member names)
    W4_aad0       Background;    // +0x004 idx1
    CScrollbarTemplate VScrollbar;     // +0x018 idx2
    CScrollbarTemplate HScrollbar;     // +0x0D4 idx3
    Block190      CloseBox;      // +0x190 idx4 (CXStr + 10 ints); eqgame's unwind entry 4
    CButtonDrawTemplate MinimizeBox;   // +0x1BC idx5; eqgame's unwind entry 5
    CButtonDrawTemplate TileBox;       // +0x1E8 idx6; eqgame's unwind entry 6
    Block214      Border;        // +0x214 idx7 (CXStr + data[13] + 4 ints)
    CS2Throw      Titlebar;      // +0x25C throw -> write7

    CXWndDrawTemplate(const CXWndDrawTemplate& src);
};

// 0x0059aad0
CXWndDrawTemplate::CXWndDrawTemplate(const CXWndDrawTemplate& src)
  : Name(src.Name), Background(src.Background), VScrollbar(src.VScrollbar), HScrollbar(src.HScrollbar), CloseBox(src.CloseBox), MinimizeBox(src.MinimizeBox), TileBox(src.TileBox), Border(src.Border), Titlebar(src.Titlebar) {
    int dsumT = ((const char*)&src)[0] + ((const char*)&src)[1] + ((const char*)&src)[2] + ((const char*)&src)[3] + ((const char*)&src)[4] + ((const char*)&src)[5] + ((const char*)&src)[6] + ((const char*)&src)[7] + ((const char*)&src)[8] + ((const char*)&src)[9] + ((const char*)&src)[10] + ((const char*)&src)[11] + ((const char*)&src)[12] + ((const char*)&src)[13] + ((const char*)&src)[14] + ((const char*)&src)[15] + ((const char*)&src)[16] + ((const char*)&src)[17] + ((const char*)&src)[18] + ((const char*)&src)[19] + ((const char*)&src)[20] + ((const char*)&src)[21] + ((const char*)&src)[22] + ((const char*)&src)[23] + ((const char*)&src)[24] + ((const char*)&src)[25] + ((const char*)&src)[26] + ((const char*)&src)[27] + ((const char*)&src)[28] + ((const char*)&src)[29] + ((const char*)&src)[30] + ((const char*)&src)[31];   // dead reads: the inline budget -- the RefPtrND copies stay inline with CSNT's copy declined (T=32; 64 identical, 128 not)
}
#pragma optimize("", on)
