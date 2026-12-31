// 0x00595b70 CTextureAnimation::AddFrame(const CUITextureInfo*, CXRect, unsigned int, CXPoint) (Mac, MMOBUGS; our earlier name: AddCell),
// builds a CUITexturePiece from the texture and the rect (0x00595c30) and adds it with
// the duration and the hotspot through AddFrame 0x00595d40. The piece is built by its constructor, so the unwind state of its
// destructor starts only after it, as in eqgame.

#include "CXStr.h"

struct CellHeader_t {
    char type;
    int  str;
    int  f08, f0C, f10;
    CellHeader_t(const CellHeader_t& src);   // 0x00595cf0 copy ctor
};

struct Coords_t { int a, b, c, d; };   // POD 0x10

// Left on purpose (measured): TextureCell_t is CUITexturePiece (0x24 B: the texture, then its rect), and its
// parameters CellHeader_t / Coords_t are CUITextureInfo / CXRect. Its ctor 0x00595c30 and copy ctor 0x00595a70 are linked
// under the names name_va.txt lists. On CUITexturePiece(CUITextureInfo, CXRect), 0x00595c30 compiles to 0xB0 bytes, not
// 0xC0: eqgame sets TextureSlot = -1 while the object is built, CUITextureInfo's inline default ctor does not, and the same
// store written in the ctor body is dropped. So the definer and its callers keep these names.
struct TextureCell_t {
    char    type;
    CXStr str;
    int     f08, f0C, f10;
    int     info0, info4, info8, infoC;

    TextureCell_t(CellHeader_t hdr, Coords_t coords);  // 0x00595c30 (ctor)
    TextureCell_t(const TextureCell_t& src);   // 0x00595a70 copy ctor
    ~TextureCell_t() {}   // (placement): explicit, in the default state (the implicit one was made under "t": mov [esi],0 vs the binary's 0x004043e4 and [esi],0)
};

#pragma optimize("t", on)
#include "CTextureAnimation.h"
int CTextureAnimation::AddFrame(const CUITextureInfo* texture, CXRect rect, unsigned int duration, CXPoint hotspot)   // 0x00595b70
{
    TextureCell_t tempCell(*((CellHeader_t*)texture), *(Coords_t*)&rect);
    return (this->*(int (CTextureAnimation::*)(TextureCell_t, int, int, int))(int (CTextureAnimation::*)(CellCore, unsigned int, CXPoint))&CTextureAnimation::AddFrame)(tempCell, duration, hotspot.x, hotspot.y);   // 0x00595d40 (the definer's CellCore / unsigned / CXPoint, the same 0x30 B of arguments)
}
#pragma optimize("", on)
