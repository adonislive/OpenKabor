// 0x00595a70 CUITexturePiece::CUITexturePiece(const CUITexturePiece&) (MMOBUGS EQClasses.h:4689; its EQClasses.cpp:8560 lists it
// between CTextureAnimation(CXStr) 0x005959b0 and AddFrame 0x00595b70), on the stand-ins below (the measured note above CellCore)
#include "Interlocked.h"
#pragma optimize("t", on)

struct CTexInfo {
    int f0, f4, f8, fC;
};

// Left on purpose: see the note above struct CellCore.
struct Cell_5a70 {
    char type;
    int* refPtr;
    int f08;
    int f0C;
    int f10;
    CTexInfo info;
    Cell_5a70* CopyFrom(Cell_5a70* src);   // 0x00595a70
};

Cell_5a70* Cell_5a70::CopyFrom(Cell_5a70* src) {   // 0x00595a70
    type = src->type;
    if (src->refPtr) {
        int zero;
        int* volatile vp = src->refPtr;
        INTERLOCKED_INCREMENT(vp, zero);
    }
    refPtr = src->refPtr;
    f08 = src->f08;
    f0C = src->f0C;
    f10 = src->f10;
    info = src->info;
    return this;
}

// Left on purpose (measured; replaces a note): 0x00595a70 is CUITexturePiece's copy ctor (Cell_5a70,
// CellCore and TextureCell_t are CUITexturePiece, CTexInfo its CXRect), here under three names: the copy ctors its callers
// construct with -- CellCore (AddFrame 0x00595d40: its by-value parameter type is part of its link name), TextureCell_t
// (AddFrame 0x00595b70, AddBlankFrame 0x00595f90: their cell's ctor 0x00595c30 needs the stand-ins, measured) -- and Cell_5a70,
// the file's own name and its UI-library key (ui_members.txt). Written as CUITexturePiece::CUITexturePiece(const
// CUITexturePiece&) : Texture(src.Texture), Rect(src.Rect) {} it compiles to these same bytes, but defining it needs it declared
// in CUITextureInfo.h, and with that declaration (plus the default ctor it then needs) the link changes: 0 of 4, the UI code
// moves 0x20 bytes from 0x00570af0 on (the CXStr::Empty keeper there no longer lands). So it keeps the stand-ins.
struct CellCore {
    char type;
    int* refPtr;
    int f08;
    int f0C;
    int f10;
    CTexInfo info;
    CellCore(const CellCore& src);
};
CellCore::CellCore(const CellCore& src)
{
    type = src.type;
    if (src.refPtr) {
        int zero;
        int* volatile vp = src.refPtr;
        INTERLOCKED_INCREMENT(vp, zero);
    }
    refPtr = src.refPtr;
    f08 = src.f08;
    f0C = src.f0C;
    f10 = src.f10;
    info = src.info;
}
// Left on purpose: see the note above struct CellCore.
struct TextureCell_t {
    char type;
    int* refPtr;
    int f08;
    int f0C;
    int f10;
    CTexInfo info;
    TextureCell_t(const TextureCell_t& src);
};
TextureCell_t::TextureCell_t(const TextureCell_t& src)
{
    type = src.type;
    if (src.refPtr) {
        int zero;
        int* volatile vp = src.refPtr;
        INTERLOCKED_INCREMENT(vp, zero);
    }
    refPtr = src.refPtr;
    f08 = src.f08;
    f0C = src.f0C;
    f10 = src.f10;
    info = src.info;
}
#pragma optimize("", on)
