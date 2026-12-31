
// 0x005a9170 CUITextureInfo::Tile (Mac, MMOBUGS EQClasses.h:4681 Tile(CXRect, unsigned long, unsigned long) const): while the texture is
// valid, copies color1 and color2 to four corners each and tiles the texture over the rect with them (Tile 0x005a91e0); else 0
#pragma optimize("t", on)

#include "CUITextureInfo.h"

// 0x005a9170
int CUITextureInfo::Tile(CXRect rect, unsigned long color1, unsigned long color2) const
{
    if (!Valid) return 0;

    volatile unsigned int buf1[4];
    volatile unsigned int buf2[4];

    // Left on purpose (measured): without the volatile buffers and reads (two plain unsigned long arrays,
    // the colours stored directly, or filled by one loop as Draw 0x005a8ee0 is) the function compiles to other code of the same size
    unsigned int c2 = *(volatile unsigned int*)&color2;
    unsigned int c1 = *(volatile unsigned int*)&color1;

    buf1[0] = c2;
    buf2[0] = c1;
    buf1[1] = c2;
    buf2[1] = c1;
    buf1[2] = c2;
    buf2[2] = c1;
    buf1[3] = c2;
    buf2[3] = c1;

    return Tile(rect, (unsigned long*)buf2, (unsigned long*)buf1);
}
#pragma optimize("", on)
