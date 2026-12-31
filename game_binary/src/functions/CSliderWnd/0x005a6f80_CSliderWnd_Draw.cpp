#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// 0x005a6f80 CSliderWnd::Draw (Mac, MMOBUGS EQClasses.h:4070 int Draw() const; vtable +0x0c): draws the middle range, the left and right end caps and
// the thumb (DrawMiddleRange 0x005a6fd0, DrawEndCapLeft 0x005a7050, DrawEndCapRight 0x005a70d0, DrawThumb 0x005a7150), stopping at the
// first that fails

#include "CSliderWnd.h"
int CSliderWnd::Draw()
{
    int r;
    if ((r = DrawMiddleRange()) < 0) return r;   // 0x005a6fd0
    if ((r = DrawEndCapLeft()) < 0) return r;   // 0x005a7050
    if ((r = DrawEndCapRight()) < 0) return r;   // 0x005a70d0
    return DrawThumb();   // 0x005a7150
}
