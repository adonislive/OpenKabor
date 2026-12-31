// 0x005963d0 CTextureAnimation::GetHotspot: the current cell's hotspot, (0, 0) when there is none

#pragma optimize("t", on)
#include "CTextureAnimation.h"
CXPoint CTextureAnimation::GetHotspot() const   // 0x005963d0
{
    int frame = GetCurFrame(); // 0x00596060
    if (frame < 0)
        return CXPoint(0, 0);
    STextureAnimationFrame* cell;
    if (frame < Cells.count && Cells.data)
        cell = &Cells.data[frame];
    else
        cell = Cells.data;
    return cell->Hotspot;
}
#pragma optimize("", on)
