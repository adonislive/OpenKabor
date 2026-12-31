#include "CTAFrameDraw.h"

// 0x005a4ec0 CTAFrameDraw::Draw (Mac, MMOBUGS): draws the 13 pieces in turn (the one-piece Draw 0x005a4f30),
// stopping at the first result below 0

#pragma optimize("t", on)
// 0x005a4ec0
int CTAFrameDraw::Draw(CXRect rect1, CXRect rect2) const   // 0x005a4ec0 (all 13 pieces)
{
    int r;
    for (int i = 0; i < 0xd; i++) {
        if ((r = Draw(rect1, rect2, i)) < 0)
            return r;
    }
    return r;
}
#pragma optimize("", on)
