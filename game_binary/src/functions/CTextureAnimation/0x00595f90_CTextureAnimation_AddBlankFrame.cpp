// 0x00595f90 CTextureAnimation::AddBlankFrame (Mac, MMOBUGS AddBlankFrame(unsigned int, CXPoint); our earlier name: CreateEmptyCell):
// adds a frame with an empty texture (CUITextureInfo(0, 0) 0x00595f70) and a zero rect through AddFrame 0x00595d40.
// Its parameters are Mac's (the same code as the one 12-byte struct it took before; as three int parameters one
// byte differs, the code reusing another parameter's slot, measured before).


#include "CXStr.h"
struct CXStr_596 {
    int rep;
};

struct CTexInfo_596 {
    int f0, f4, f8, fC;
};

// 20-byte header (CUITextureInfo), built in place by its ctor 0x00595f70
struct CellHeader_t {
    char type;
    int  f04, f08, f0c, f10;
    CellHeader_t(int p1, int p2);            // 0x00595f70 in-place ctor
    CellHeader_t(const CellHeader_t&);     // forces in-place construction (never called)
};

// 16-byte coord block (CXRect), no ctor, as AddFrame 0x00595b70 has it
struct Coords_t {
    int x1, y1, x2, y2;
};

// 36-byte texture cell - copy ctor (0x00595a70) + inline dtor
// Left on purpose (measured): TextureCell_t is CUITexturePiece (0x24 B: the texture, then its rect
// CTexInfo_596), and its parameters CellHeader_t / Coords_t are CUITextureInfo / CXRect. Its ctor 0x00595c30 and copy
// ctor 0x00595a70 are linked under the names name_va.txt lists. On CUITexturePiece(CUITextureInfo, CXRect), 0x00595c30
// compiles to 0xB0 bytes, not 0xC0: eqgame sets TextureSlot = -1 while the object is built, CUITextureInfo's inline
// default ctor does not, and the same store written in the ctor body is dropped. So the definer and its callers keep
// these names (AddFrame 0x00595b70 too).
struct TextureCell_t {
    char    type;
    CXStr_596 str;   // +4
    int     f08, f0C, f10;
    CTexInfo_596 info;

    TextureCell_t(CellHeader_t hdr, Coords_t coords);  // 0x00595c30 (CUITexturePiece(CUITextureInfo, CXRect))
    TextureCell_t(const TextureCell_t& src);   // 0x00595a70 (CUITexturePiece's copy ctor)
    ~TextureCell_t() { if (str.rep) ((CXStr*)(&str))->FreeRep(str.rep); str.rep = 0; } // 0x00575dc0; str.rep = 0: the binary's 0x004043e4 form
};


#include "CTextureAnimation.h"   // AddFrame 0x00595d40 (the real header, object-equal)

#pragma optimize("t", on)
int CTextureAnimation::AddBlankFrame(unsigned int duration, CXPoint hotspot)   // 0x00595f90
{
    Coords_t coords;
    coords.x1 = 0; coords.y1 = 0; coords.x2 = 0; coords.y2 = 0;
    TextureCell_t tempAnim(CellHeader_t(0, 0), coords);

    return (this->*(int (CTextureAnimation::*)(TextureCell_t, int, int, int))(int (CTextureAnimation::*)(CellCore, unsigned int, CXPoint))&CTextureAnimation::AddFrame)(tempAnim, duration, hotspot.x, hotspot.y);   // 0x00595d40 (definer takes CellCore, unsigned, CellRect)
}
#pragma optimize("", on)
