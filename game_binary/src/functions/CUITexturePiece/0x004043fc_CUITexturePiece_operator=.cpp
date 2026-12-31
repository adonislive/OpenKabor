
// 0x004043fc CUITexturePiece::operator=
// thiscall, 1 stack arg (the source piece), RET 4, returns this
// Copies the texture's Valid byte, its name through CXStr::operator= (0x00576140), its three ints, then the rect
// ============================================================
#include "CXStr.h"
#include "CUITextureInfo.h"

// 0x004043fc
CUITexturePiece& CUITexturePiece::operator=(const CUITexturePiece& src)
{
    Texture.Valid = src.Texture.Valid;
    Texture.Name = src.Texture.Name;   // 0x00576140
    Texture.Width = src.Texture.Width;
    Texture.Height = src.Texture.Height;
    Texture.TextureSlot = src.Texture.TextureSlot;
    Rect.left = src.Rect.left;
    Rect.top = src.Rect.top;
    Rect.right = src.Rect.right;
    Rect.bottom = src.Rect.bottom;
    return *this;
}
