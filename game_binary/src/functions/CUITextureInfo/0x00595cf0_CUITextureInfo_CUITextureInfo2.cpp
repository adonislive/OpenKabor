#include "Interlocked.h"

// 0x00595cf0 CUITextureInfo::CUITextureInfo(const CUITextureInfo&) (MMOBUGS EQClasses.h:4673; EQClasses.cpp:8569, between
// CUITexturePiece(CUITextureInfo, CXRect) 0x00595c30 and AddFrame 0x00595d40), on the stand-ins below
// Left on purpose (measured; replaces a note): 0x00595cf0 is CUITextureInfo's copy ctor (TextureCell_t,
// CellHeader_t, ObjProp_t, TC_base and TexNTND below are CUITextureInfo), under five fold names: the copy ctors its callers
// construct with (AddFrame 0x00595b70 CellHeader_t, ArrayClass<STextureAnimationFrame>::Assure 0x005965d0 ObjProp_t, CSpellGemWnd::Init 0x005a5d50
// TC_base, CXWndDrawTemplate's copy constructor 0x0059aad0 TexNTND) and the file's own TextureCell_t::CopyConstruct (name_va.txt). Defined as
// CUITextureInfo::CUITextureInfo(const CUITextureInfo&) it has to be declared in CUITextureInfo.h, and declared there out of
// line it changes CSidlManager 0x00599eb0, which copies a CUITextureInfo inline as eqgame does (with the declaration alone the
// link has one unresolved ??0CUITextureInfo, from that object). So it keeps the stand-ins.
// Left on purpose: see the note above.
struct TextureCell_t {
    char field0;
    char pad_01[3];
    int* rep;
    int field8;
    int fieldC;
    int field10;
    TextureCell_t* CopyConstruct(TextureCell_t* sourceCell);   // 0x00595cf0
};

#pragma optimize("t", on)
TextureCell_t* TextureCell_t::CopyConstruct(TextureCell_t* sourceCell)   // 0x00595cf0
{
    field0 = sourceCell->field0;
    int* p = sourceCell->rep;
    if (p) {
        int zero;
        int* volatile vp = p;
        INTERLOCKED_INCREMENT(vp, zero);
    }
    rep = sourceCell->rep;
    field8 = sourceCell->field8;
    fieldC = sourceCell->fieldC;
    field10 = sourceCell->field10;
    return this;
}

// the same function as the copy constructor four callers construct with (each under its own element name:
// AddFrame 0x00595b70 CellHeader_t, ArrayClass<STextureAnimationFrame>::Assure 0x005965d0 ObjProp_t, CSpellGemWnd::Init 0x005a5d50 TC_base, CXWndDrawTemplate's
// copy constructor 0x0059aad0 TexNTND) -- the same code (a copy constructor returns this as the function above does); fold lines
// Left on purpose: see the note above struct TextureCell_t.
struct CellHeader_t {
    char field0;
    char pad_01[3];
    int* rep;
    int field8;
    int fieldC;
    int field10;
    CellHeader_t(const CellHeader_t& sourceCell);
};
CellHeader_t::CellHeader_t(const CellHeader_t& sourceCell)
{
    field0 = sourceCell.field0;
    int* p = sourceCell.rep;
    if (p) {
        int zero;
        int* volatile vp = p;
        INTERLOCKED_INCREMENT(vp, zero);
    }
    rep = sourceCell.rep;
    field8 = sourceCell.field8;
    fieldC = sourceCell.fieldC;
    field10 = sourceCell.field10;
}
// Left on purpose: see the note above struct TextureCell_t.
struct ObjProp_t {
    char field0;
    char pad_01[3];
    int* rep;
    int field8;
    int fieldC;
    int field10;
    ObjProp_t(const ObjProp_t& sourceCell);
};
ObjProp_t::ObjProp_t(const ObjProp_t& sourceCell)
{
    field0 = sourceCell.field0;
    int* p = sourceCell.rep;
    if (p) {
        int zero;
        int* volatile vp = p;
        INTERLOCKED_INCREMENT(vp, zero);
    }
    rep = sourceCell.rep;
    field8 = sourceCell.field8;
    fieldC = sourceCell.fieldC;
    field10 = sourceCell.field10;
}
// Left on purpose: see the note above struct TextureCell_t.
struct TC_base {
    char field0;
    char pad_01[3];
    int* rep;
    int field8;
    int fieldC;
    int field10;
    TC_base(const TC_base& sourceCell);
};
TC_base::TC_base(const TC_base& sourceCell)
{
    field0 = sourceCell.field0;
    int* p = sourceCell.rep;
    if (p) {
        int zero;
        int* volatile vp = p;
        INTERLOCKED_INCREMENT(vp, zero);
    }
    rep = sourceCell.rep;
    field8 = sourceCell.field8;
    fieldC = sourceCell.fieldC;
    field10 = sourceCell.field10;
}
// Left on purpose: see the note above struct TextureCell_t.
struct TexNTND {
    char field0;
    char pad_01[3];
    int* rep;
    int field8;
    int fieldC;
    int field10;
    TexNTND(const TexNTND& sourceCell);
};
TexNTND::TexNTND(const TexNTND& sourceCell)
{
    field0 = sourceCell.field0;
    int* p = sourceCell.rep;
    if (p) {
        int zero;
        int* volatile vp = p;
        INTERLOCKED_INCREMENT(vp, zero);
    }
    rep = sourceCell.rep;
    field8 = sourceCell.field8;
    fieldC = sourceCell.fieldC;
    field10 = sourceCell.field10;
}
