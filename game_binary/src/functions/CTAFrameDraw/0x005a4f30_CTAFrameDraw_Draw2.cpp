#include "CTextureAnimation.h"
#include "CTAFrameDraw.h"

#include "CXRect.h"
// 0x005a4f30 CTAFrameDraw::Draw, the one-piece form (Mac, MMOBUGS): the piece's rect (GetPieceRect 0x005a5170), then its
// animation drawn there (CTextureAnimation::Draw 0x00596140)

#pragma optimize("t", on)
// 0x005a4f30
int CTAFrameDraw::Draw(CXRect rect1, CXRect rect2, int piece) const   // 0x005a4f30 (one piece)
{
    if (piece < 0 || piece >= 0xd) return 0;
    int ret = 0;
    (((CTAFrameDraw*)this)->*(CXRect* (CTAFrameDraw::*)(CXRect*, CXRect, int))&CTAFrameDraw::GetPieceRect)(&rect1, rect1, piece); // 0x005a5170 (left on purpose: its by-value result lands in rect1 itself, as eqgame's code)
    CTextureAnimation* anim = Pieces[piece];
    if (anim) {
        ret = anim->Draw(rect1, rect2, -1, 0xff000000);
    }
    return ret;
}
#pragma optimize("", on)
