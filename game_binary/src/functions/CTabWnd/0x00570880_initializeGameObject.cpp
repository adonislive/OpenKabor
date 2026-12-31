#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x00570880 initializeGameObject

#pragma optimize("t", on)

extern "C" {
    extern int g_0x0062ffe0;   // defined in EQ_Main_data.cpp
}

// Left on purpose (measured): S0 is the template's Name (a CXStr) and S1 its Background (a CUITextureInfo, its
// name held as the rep) with no ctor for the name: initM8 (GameObject_t below) stores Background's Name (s1.Name)
// from s1's initializer, which places that store before Background's own stores, as eqgame orders them.
// Stored by S1's own ctor instead, the function is still 0x220 bytes but its bytes change (the section's checksum
// moves from eqgame's 60006355 to 080C3666).
// s0 destructible @0: rep@0.
#pragma optimize("", on)
struct S0 {
    int rep;
    S0() { rep = 0; }
    ~S0() { if (rep) ((CXStr*)&rep)->FreeRep(rep);  rep = 0; }   // 0x00575dc0
};
#pragma optimize("t", on)

// s1 destructible @4 (0x14 bytes -> subobj1 @0x18): Valid@4 (this+0), Name@8 (this+4), TextureSlot@0x14 (this+0x10).
// orig unwind[1]: mov ecx,[ebp-0x18]; add ecx,4; jmp 0x004043e4 (destroys the CXStr at this+4).
#pragma optimize("", on)   // (placement): S1 in the default state, so its dtor's copy is the binary's 0x004043e4
struct S1 {   // CUITextureInfo.h's member names
    unsigned char Valid;   // +0x00 (template +0x04)
    int Name;              // +0x04 (template +0x08) the CXStr's rep
    int Width;             // +0x08
    int Height;            // +0x0C
    int TextureSlot;       // +0x10 (template +0x14)
    S1(int) {                                // arg: GameObject_t's initM8 (the Name store), between m0 and s1
        Valid = 0;
        int neg = -1;
        TextureSlot = neg;
    }
    ~S1() { if (Name) ((CXStr*)&Name)->FreeRep(Name); Name = 0; }   // 0x00575dc0; Name = 0: the binary's 0x004043e4 form
};
#pragma optimize("t", on)   // back to the file's state after it

#include "CButtonDrawTemplate.h"   // the real class (object-equal)
// Left on purpose: the definer's declaration -- 0x00570aa0 (CUITextureInfo/0x00570aa0_CUITextureInfo_CUITextureInfo1.cpp) is still defined on ObjState_t under that link name (name_va.txt), so the call goes through it.
struct ObjState_t { ObjState_t* InitTextureInfo(); };   // 0x00570aa0; definer's declaration (?InitTextureInfo@ObjState_t@@QAEPAU1@XZ)


#include "CTAFrameDraw.h"   // the real class, ctor 0x005a4e20 (object-equal)

// Left on purpose (measured): CUITextureInfo is a local copy with the two forms this function has: the first
// scrollbar's default ctor calls 0x00570aa0 (defined on ObjState_t, see the note above), the second's is the inline (int) form.
// CUITextureInfo.h has no (int) form: the file does not compile on it.
struct CUITextureInfo {   // the real class (CUITextureInfo.h, 0x14 B), a local view. Was ObjState_tRaw (the
                          // first scrollbar's, a call of 0x00570aa0) and the second scrollbar's inline stores (SubB's fields)
    unsigned char Valid;   // +0x00
    int Name;              // +0x04  the CXStr's rep
    int Width;             // +0x08
    int Height;            // +0x0C
    int TextureSlot;       // +0x10
    CUITextureInfo() { ((ObjState_t*)this)->InitTextureInfo(); }   // 0x00570aa0
    CUITextureInfo(int) {   // the second scrollbar's inline form
        int z = 0;
        int neg = -1;
        Name = z;
        Valid = (unsigned char)z;
        TextureSlot = neg;
    }
};

// Left on purpose: CScrollbarTemplate is a local copy with the header's field names and the two ctor forms the original
// inlines here; CScrollbarTemplate.h has one inline ctor (0x00599eb0's form) and an inline dtor, and includes CUITextureInfo.h
// (see the note on CUITextureInfo: the file does not compile on it).
struct CScrollbarTemplate {   // the real class (CScrollbarTemplate.h, 0xBC B), a local view with the two forms the original
                              // inlines. Was the views SubA / SubB, whose own dtor copies (??1SubA / ??1SubB)
                              // never fold with ~CScrollbarTemplate's (EH copies fold only under one name): now one name
    CXStr Name;                  // +0x00
    CButtonDrawTemplate UpButton;    // +0x04
    CButtonDrawTemplate DownButton;    // +0x30
    CTAFrameDraw Thumb;          // +0x5c
    CUITextureInfo Middle;         // +0xa4
    int MiddleTint;              // +0xb8
    CScrollbarTemplate();      // the first scrollbar
    CScrollbarTemplate(int);   // the second
    ~CScrollbarTemplate();     // 0x00570b10, out of line (CSidlManager 0x00599eb0 / CXWndDrawTemplate 0x00570c10 produce it)
};
inline CScrollbarTemplate::CScrollbarTemplate()
    : UpButton(0), Thumb(CXStr((const char*)&g_0x0062ffe0))   // UpButton inline zeroing, DownButton the call (0x00570ac0)
{
    int neg = -1;
    MiddleTint = neg;
}
inline CScrollbarTemplate::CScrollbarTemplate(int)
    : Thumb(CXStr((const char*)&g_0x0062ffe0)), Middle(0)   // UpButton / DownButton the call (0x00570ac0)
{
    int neg = -1;
    MiddleTint = neg;
}

// Left on purpose: 0x00570880 is CXWndDrawTemplate's default ctor (Mac CXWndDrawTemplate::CXWndDrawTemplate()),
// called out of line for the default template 0x00809990. CXWndDrawTemplate.h's default ctor is the inline form 0x0059a5a0
// inlines; this one's body differs (its scrollbars are built in the two forms of CTabWnd/0x00570880's local CScrollbarTemplate),
// so the two cannot share the name and this one keeps its own link name ??0GameObject_t@@QAE@XZ (name_va.txt).
// Left on purpose: GameObject_t -- see the note above.
struct GameObject_t {
    S0  m0;      // @0 Name (Background's Name @8 is written by initM8() in the s1 initializer)
    S1  s1;      // @4..0x17 Background (writes Valid @4, TextureSlot @0x14)
    CScrollbarTemplate subobj1;
    CScrollbarTemplate subobj2;
    CButtonDrawTemplate arr0;
    CButtonDrawTemplate arr1;
    CButtonDrawTemplate arr2;
    CTAFrameDraw btn3;
    CTAFrameDraw btn4;
    int initM8() { s1.Name = 0; return 0; }   // Background's Name (+0x08), stored before s1 is built. Left on purpose: see the note above struct S0.
    GameObject_t();
};
// 0x00570880
GameObject_t::GameObject_t()
    : s1(initM8()), subobj2(0), arr0(0), arr1(0), arr2(0), btn3(CXStr((const char*)&g_0x0062ffe0)),   // arr0..2 inline zeroing   // s1 arg: m8 @8
      btn4(CXStr((const char*)&g_0x0062ffe0))
{
}

#pragma optimize("", on)
