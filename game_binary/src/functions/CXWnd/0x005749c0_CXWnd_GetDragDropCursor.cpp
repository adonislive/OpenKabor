
// 0x005749c0 CXWnd::GetDragDropCursor (Zeal's vtable slot 28, MMOBUGS, Mac GetDragDropCursor(SDragDropInfo*) const): the window's
// GetCursorToDisplay (slot 12, 0x00573e80). OnClickStickCursor (Zeal's vtable slot 31) has the same code, folded on it

#pragma optimize("t", on)


#include "CXWnd.h"
// 0x005749c0
CTextureAnimation* CXWnd::GetDragDropCursor(SDragDropInfo* info) const   // CXWnd vtable 0x005eaa94 slot 28 (0x005749c0)
{
    return GetCursorToDisplay();   // slot 12, vtable +0x30
}

CTextureAnimation* CXWnd::OnClickStickCursor(CClickStickInfo* info) const   // CXWnd vtable 0x005eaa94 slot 31 = 0x005749c0: the same code, folded (compiler_generated.txt fold line)
{
    return GetCursorToDisplay();
}
