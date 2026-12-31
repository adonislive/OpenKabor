
// 0x005a9070 CUITexturePiece::Draw (Mac, MMOBUGS EQClasses.h:4694 Draw(CXRect, CXRect, unsigned long, unsigned long) const): draws its part of
// the texture (Rect, the source) into dest, clipped (CUITextureInfo::Draw 0x005a8ee0)
#include "CUITextureInfo.h"

#pragma optimize("t", on)
// 0x005a9070
int CUITexturePiece::Draw(CXRect dest, CXRect clip, unsigned long color, unsigned long flags) const   // 0x005a9070
{
    return Texture.Draw(Rect, dest, clip, color, flags);   // 0x005a8ee0
}
#pragma optimize("", on)
