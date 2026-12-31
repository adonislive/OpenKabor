#include "CXWnd.h"
#include "CSliderWnd.h"
#include "CTextureAnimation.h"

// 0x005a70d0 CSliderWnd::DrawEndCapRight (MMOBUGS EQClasses.h:4081 int DrawEndCapRight() const; our earlier name: DrawSliderThumb): draws the right
// end cap in its rect (GetEndCapRightRect 0x005a6e90), clipped to the client (CTextureAnimation::Draw 0x00596140, GetClientClipRect
// 0x00574c10)
#pragma optimize("t", on)




int CSliderWnd::DrawEndCapRight() const   // 0x005a70d0
{
    CXRect clipRect;

    CXRect boundsRect = GetEndCapRightRect(); // 0x005a6e90
    CTextureAnimation* anim = EndCapRight;
    return anim->Draw(boundsRect, GetClientClipRect(), -1, 0xFF000000); // 0x00574c10
}
