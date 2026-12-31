extern unsigned char g_0x0062a864;   // 0x0062a864: CXWnd::sm_byCurrentAlpha (Mac, MMOBUGS EQClasses.h:564), the current drawing alpha (CXWnd::DoAllDrawing 0x00573fb0 sets it for each window)
// 0x005a91e0 CUITextureInfo::Tile (Mac, MMOBUGS EQClasses.h:4680 Tile(CXRect, unsigned long*, unsigned long*) const): while the texture is
// valid, scales the alpha of the four first colours by the current drawing alpha (g_0x0062a864) and hands the texture, the rect
// and the colours to UITextureInfo_Tile 0x00435ba8 (Mac's name); else 0

#pragma optimize("t", on)


#include "CUITextureInfo.h"

extern "C" int UITextureInfo_Tile(const CUITextureInfo* self, CXRect rect, unsigned long* topColors, unsigned long* bottomColors);   // 0x00435ba8; UITextureInfo_Tile

// 0x005a91e0
int CUITextureInfo::Tile(CXRect rect, unsigned long* topColors, unsigned long* bottomColors) const
{
    if (!Valid) return 0;

    unsigned long* p = topColors;
    int count = 4;
    do {
        unsigned int color = *p;
        int alpha = (int)(color >> 24);
        alpha = (alpha * (int)g_0x0062a864 / 255) & 0xFF;
        *p = ((unsigned int)alpha << 24) | (color & 0xFFFFFF);
        ++p;
        --count;
    } while (count != 0);

    return UITextureInfo_Tile(this, rect, topColors, bottomColors);   // 0x00435ba8
}
