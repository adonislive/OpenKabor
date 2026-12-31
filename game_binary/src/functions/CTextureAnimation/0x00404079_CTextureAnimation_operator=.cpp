// 0x00404079 CTextureAnimation_operator=
#include "CXStr.h"
#include "CTextureAnimation.h"
// 0x00404079 (on the real fields -- was a view of this and src with its own field names)
CTextureAnimation& CTextureAnimation::operator=(const CTextureAnimation& src)   // 0x00404079
{
    Name = src.Name;   // 0x00576140
    Cells = src.Cells;   // 0x00404100 ArrayClass<STextureAnimationFrame>::operator=
    TotalTime = src.TotalTime; CurCell = src.CurCell; LastTick = src.LastTick; Size.cx = src.Size.cx; Size.cy = src.Size.cy;
    Paused = src.Paused; Cycle = src.Cycle; Grid = src.Grid; Vertical = src.Vertical;
    CellWidth = src.CellWidth; CellHeight = src.CellHeight; GridCell = src.GridCell; TexRect.left = src.TexRect.left;
    TexRect.top = src.TexRect.top; TexRect.right = src.TexRect.right; TexRect.bottom = src.TexRect.bottom;
    return *this;
}
