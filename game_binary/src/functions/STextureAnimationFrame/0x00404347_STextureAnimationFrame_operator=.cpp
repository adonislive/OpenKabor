// 0x00404347 STextureAnimationFrame::operator=
// thiscall, 1 stack param, returns this. Our earlier name: Element::CopyFrom (copyArrayElement).
// The temp piece is built by AnimProp_t's __forceinline memberwise copy ctor (overrides the /Ob1 budget) so the whole copy
// inlines; its name is constructed in place through CXStr's copy ctor (reference count) -> EH arm deferred past the branch.

#include "Interlocked.h"

#include "CXStr.h"
#include "CUITextureInfo.h"   // CUITexturePiece::operator= 0x004043fc
#include "CTextureAnimation.h"   // STextureAnimationFrame

struct CXRect_ae {
    int left;
    int top;
    int right;
    int bottom;
};

// Left on purpose (measured): AnimProp_t is a view of CUITexturePiece, used for the temp. With a real
// CUITexturePiece temp (built by its implicit copy ctor) this compiles to 0x71 bytes, not 0x9D: eqgame builds the temp piece
// in place (its name's reference count raised inline), while the implicit copy ctor is called out of line; AnimProp_t's
// __forceinline copy ctor gives eqgame's form. The function itself is on the real class (4 of 4).
struct AnimProp_t {
    char field_0;
    char pad[3];
    CXStr sub;
    int field_8;
    int field_c;
    int field_10;
    CXRect_ae rect;
    __forceinline AnimProp_t(const AnimProp_t& s)
        : field_0(s.field_0), sub(s.sub), field_8(s.field_8),
          field_c(s.field_c), field_10(s.field_10), rect(s.rect) {}
};

#pragma optimize("s", on)
STextureAnimationFrame& STextureAnimationFrame::operator=(const STextureAnimationFrame& src)   // 0x00404347
{
    this->Duration = src.Duration;
    int p28 = src.Hotspot.x;
    int p2c = src.Hotspot.y;
    this->Hotspot.x = p28;
    this->Hotspot.y = p2c;
    AnimProp_t temp(*(const AnimProp_t*)&src.Piece);
    Piece.operator=(*(const CUITexturePiece*)&temp);   // 0x004043fc
    return *this;
}
