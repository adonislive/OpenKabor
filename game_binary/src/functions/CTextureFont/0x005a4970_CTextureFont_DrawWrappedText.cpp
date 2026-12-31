// 0x005a4970 CTextureFont::DrawWrappedText (Mac; MMOBUGS's list at this address): the other DrawWrappedText 0x005a4a30
// in the rect {x, y, x + maxWidth, clipRect.bottom}

#include "CXStr.h"
#include "CXRect.h"
#include "CTextureFont.h"

#pragma optimize("t", on)
int CTextureFont::DrawWrappedText(CXStr text, int x, int y, int maxWidth, CXRect clipRect, unsigned long color, unsigned short flag, int alpha) const   // 0x005a4970
{
    CXRect textRect;
    textRect.left = x;
    textRect.top = y;
    textRect.right = x + maxWidth;
    textRect.bottom = clipRect.bottom;
    return DrawWrappedText(text, textRect, clipRect, color, flag, alpha);   // 0x005a4a30
}
#pragma optimize("", on)
