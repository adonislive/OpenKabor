#include "CPlayerWnd.h"

// 0x0042ede3 CPlayerWnd_Draw
// __thiscall ECX=this, no stack params, returns int 0
// EBP frame, vtable call GetClientRect at +0xd8, struct-by-value MOVSD copies

#include "CXWnd.h"




int CPlayerWnd::Draw()   // 0x0042ede3
{
    if (DrawLassoFlag != 0) {
        CXRect lassoRect = GetClientRect();
        CXRect clipRect = ((CXWnd*)(this))->GetClientClipRect(); // 0x00574c10
        CXWnd::DrawLasso(lassoRect, 0xffff0000, clipRect);   // 0x005741b0
    }
    return 0;
}
