#include "CTabWnd.h"

// 0x00593930 CTabWnd::GetPageClientRect (MMOBUGS CXRect GetPageClientRect() const; was ours, GetTabContentRect): the page rect
// (TabContentOffsets, SetPageRect 0x00593c90's) plus the client rect's top-left
#pragma optimize("t", on)
CXRect CTabWnd::GetPageClientRect() const   // 0x00593930
{
    CXRect offsets = TabContentOffsets;

    CXRect* clientRect = &GetClientRect();
    int clientLeft = clientRect->left;
    int clientTop = clientRect->top;

    offsets.left += clientLeft;
    offsets.right += clientLeft;
    offsets.top += clientTop;
    offsets.bottom += clientTop;
        return *(CXRect*)&offsets;
}
#pragma optimize("", on)
