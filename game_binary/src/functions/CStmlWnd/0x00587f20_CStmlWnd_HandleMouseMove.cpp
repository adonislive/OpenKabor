#include "CStmlWnd.h"
#include "CXWnd.h"
// 0x00587f20 CStmlWnd::HandleMouseMove (Mac, MMOBUGS HandleMouseMove(CXPoint, unsigned int); slot 23): passes the move to the parent,
// clears HoverElementId and finds the link under the mouse (HandleMouseMoveLinesInRect 0x00587f90)
#pragma optimize("t", on)

// (local struct CXRect: now CXRect.h)


// 0x00587f20 (was the stand-in CStmlWnd::g_0x00587f20 -- the real virtual, so the vtable slot reaches it)
int CStmlWnd::HandleMouseMove(int x, int y, unsigned int flags)
{
    if (ParentWnd != 0)
        ParentWnd->HandleMouseMove(x, y, flags);   // slot 23 (CXWnd's 0x00575500)

    HoverElementId = -1;

    CXRect clip;
    return (this->*(int (CStmlWnd::*)(int, int, int, ArrayClass2<stub_destroyStyledTextElementsArray>*, CXRect))&CStmlWnd::HandleMouseMoveLinesInRect)(x, y, flags, &StyledElements, GetClientClipRect()); // 0x00587f90 (left on purpose: the clip rect passed as the CXRect GetClientClipRect returns, the definer's parameter being its own StyleRect_587f90); 0x00574c10
}
