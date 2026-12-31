// 0x005a4ea0 CTAFrameDraw::Set (Mac, MMOBUGS): copies the 13 pieces
// The loop indexes both arrays on purpose: a pointer-increment loop gives other code.
#pragma optimize("t", on)
#include "CTAFrameDraw.h"

void CTAFrameDraw::Set(CTextureAnimation** const src)   // 0x005a4ea0
{
    for (int i = 0; i < 13; i++) {
        Pieces[i] = src[i];
    }
}
#pragma optimize("s", on)
