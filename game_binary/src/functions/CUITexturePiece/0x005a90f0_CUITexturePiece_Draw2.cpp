
// 0x005a90f0 CUITexturePiece::Draw (Mac, MMOBUGS EQClasses.h:4693 Draw(CXRect, CXRect, CXRect, unsigned long, unsigned long) const): draws the
// src part of its texture into dest, clipped (CUITextureInfo::Draw 0x005a8ee0)
#include "CUITextureInfo.h"

#pragma optimize("t", on)
// 0x005a90f0
int CUITexturePiece::Draw(CXRect src, CXRect dest, CXRect clip, unsigned long color, unsigned long flags) const   // 0x005a90f0
{
    return Texture.Draw(src, dest, clip, color, flags);   // 0x005a8ee0
}
#pragma optimize("", on)
