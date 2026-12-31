#include "CXWnd.h"
#include "CSliderWnd.h"
#include "CTextureAnimation.h"

// 0x005a7050 CSliderWnd::DrawEndCapLeft (MMOBUGS EQClasses.h:4080 int DrawEndCapLeft() const; our earlier name: DrawSliderTexture): draws the left end
// cap in its rect (GetEndCapLeftRect 0x005a6e20), clipped to the client (CTextureAnimation::Draw 0x00596140, GetClientClipRect 0x00574c10)
#pragma optimize("t", on)




int CSliderWnd::DrawEndCapLeft() const   // 0x005a7050
{
    CXRect clipRect;

    CXRect boundsRect = GetEndCapLeftRect(); // 0x005a6e20
    CTextureAnimation* anim = EndCapLeft;
    return anim->Draw(boundsRect, GetClientClipRect(), -1, 0xFF000000); // 0x00574c10
}
