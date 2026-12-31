#include "CXWnd.h"
#include "CSliderWnd.h"
#include "CTextureAnimation.h"

// 0x005a6fd0 CSliderWnd::DrawMiddleRange (MMOBUGS EQClasses.h:4082 int DrawMiddleRange() const; our earlier name: drawSliderAnimation): draws the
// background in the middle range (GetMiddleRangeRect 0x005a6d90), clipped to the client (CTextureAnimation::Draw 0x00596140,
// GetClientClipRect 0x00574c10)
#pragma optimize("t", on)
int CSliderWnd::DrawMiddleRange() const   // 0x005a6fd0
{
    CXRect clipRect;

    CXRect boundsRect = GetMiddleRangeRect();   // 0x005a6d90
    CTextureAnimation* anim = Background;
    return anim->Draw(boundsRect, GetClientClipRect(), -1, 0xFF000000); // 0x00596140; 0x00574c10
}
