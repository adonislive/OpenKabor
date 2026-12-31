#include "CXWndDrawTemplate.h"
// 0x005750a0 CXWnd::GetTileBoxTemplate (MMOBugs GetTileBoxTemplate() const): with title bar + tile box (style 0x14),
// the tile-box template DrawTemplate +0x1e8 (the one DrawTileBox 0x005728b0 draws)
#include "CXWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

const CButtonDrawTemplate* CXWnd::GetTileBoxTemplate() const   // 0x005750a0
{
    if ((WindowStyleFlags & 0x14) == 0x14 && DrawTemplate != 0)
        return &DrawTemplate->TileBox;
    return 0;
}
