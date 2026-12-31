// 0x00595c30 CUITexturePiece::CUITexturePiece(CUITextureInfo, CXRect) (MMOBUGS EQClasses.h:4690; EQClasses.cpp:8566, after
// AddFrame 0x00595b70), on the stand-ins below (the measured note above TextureCell_t)

extern "C" {
}

#include "CXStr.h"   // (placement): before the pragma; "t" now from TC_5c30 on, so the element dtors below are made in the default state

struct Rect_5c30 {
    int field14;
    int field18;
    int field1C;
    int field20;
    Rect_5c30() { field20 = 0; field1C = 0; field18 = 0; field14 = 0; }
};

struct TC_base {
    char field0;
    CXStr name;
    int field8;
    int fieldC;
    int field10;
    TC_base() : field10(-1) {}
    ~TC_base() {}   // explicit, default state: the copy is the binary's 0x004043e4 (and [esi],0)
};

// The by-value parameters (the unwind's state 0 destroys the head's CXStr at +4 by 0x004043e4): the cell head (id,
// the name, three ints) and the coordinates.: ONE parameter type set for all three names of this ctor (was
// CellKey_5c30 + 7 ints / CellHeader_t + Coords_t / CellHeader_596 + CoordBlock_596), so the three copies' unwind funclets
// call the same dtor name and ICF folds them into one copy at 0x00595c30.
struct CellHeader_t {   // CUITextureInfo's layout (CUITextureInfo.h): Valid, Name, Width, Height, TextureSlot
    int id;
    CXStr name;
    int Width;
    int Height;
    int TextureSlot;
    ~CellHeader_t() {}
};
struct Coords_t { int leftX; int topY; int rightX; int bottomY; };
#pragma optimize("t", on)
// ONE name for the cell ctor (was TC_5c30 here + TextureCell_t for AddFrame 0x00595b70 + Cell_5a70 for
// AddBlankFrame 0x00595f90; an EH-carrying copy folds only under one name, so the three names were three copies)
// Left on purpose (measured; replaces a note): 0x00595c30 is CUITexturePiece's ctor from a
// CUITextureInfo and a CXRect (MMOBUGS CUITexturePiece(CUITextureInfo, CXRect)); TextureCell_t / TC_base / Rect_5c30 /
// CellHeader_t / Coords_t stand for CUITexturePiece / CUITextureInfo / CXRect. It is defined under the link names
// name_va.txt lists, which its callers use. Written on the real classes it compiles to 0xB0 bytes, not 0xC0: TC_base's ctor
// stores TextureSlot = -1 while the object is built (eqgame does), CUITextureInfo's inline default ctor does not, and the
// same store written in the body is dropped. So it keeps the stand-ins.
struct TextureCell_t : TC_base {
    Rect_5c30 rect;
    TextureCell_t(CellHeader_t key, Coords_t c);
};

TextureCell_t::TextureCell_t(CellHeader_t key, Coords_t c)
{
    field0 = key.id;
    name = key.name;
    field8 = key.Width;
    fieldC = key.Height;
    field10 = -1;
    Rect_5c30* rp = &rect;
    rp->field14 = c.leftX;
    rp->field18 = c.topY;
    rp->field1C = c.rightX;
    rp->field20 = c.bottomY;
}
#pragma optimize("", on)
