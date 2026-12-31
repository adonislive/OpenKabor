
// 0x0057d070 CListWnd::GetCursorToDisplay (Mac, MMOBUGS GetCursorToDisplay() const; slot 12): the resize cursor's animation while a
// separator is hovered or dragged, else CXWnd's 0x00573e80

#include "CListWnd.h"
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).

#pragma optimize("t", on)



// 0x0057d070
CTextureAnimation* CListWnd::GetCursorToDisplay() const
{
    if (HoverSeparator != -1 || DraggingSeparator != -1)
        return (CTextureAnimation*)0x809ed0;   // left on purpose (measured, check 16, twice): g_CursorResizeEW's address, the vertical-resize cursor animation (a CTextureAnimation, CXWndManager_data.cpp); written as &g_CursorResizeEW the function's code is identical but the build is 0 of 4
    return CXWnd::GetCursorToDisplay();
}
