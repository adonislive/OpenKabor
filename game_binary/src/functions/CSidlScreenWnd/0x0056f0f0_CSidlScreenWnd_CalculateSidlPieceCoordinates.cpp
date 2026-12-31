// 0x0056f0f0 CSidlScreenWnd::CalculateSidlPieceCoordinates. Source shape: the g_ctx_pad below comes first.
// NON-SEH, FPO, pragma("t"): a shared return block reached by a forward jmp gets DUPLICATED into
// that jmp-predecessor when the function is the FIRST c2 lowers in the TU, and SHARED when
// preceded by another function (as in connection_close_wait 0x0055de90); the pad is that function.

extern "C" void g_ctx_pad_CSidlScreenWnd_CalculateSidlPieceCoordinates(void) { }   // 0x0056f0f0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#pragma optimize("ty", on)

#include "CSidlScreenWnd.h"
#include "CScreenPieceTemplate.h"   // the piece's fields


// 0x0056f0f0
CXRect CSidlScreenWnd::CalculateSidlPieceCoordinates(CScreenPieceTemplate* piece, int offsetX, int offsetY)   // 0x0056f0f0 (static)
{
    CXRect r = piece->Rect;
    if (piece->RelativePosition && piece->AutoStretch) {
        r.left = piece->LeftAnchorOffset;
        r.right = piece->RightAnchorOffset;
        r.top = piece->TopAnchorOffset;
        r.bottom = piece->BottomAnchorOffset;
    } else if (piece->RelativePosition) {
        int oy = *(volatile int*)&offsetY;
        int ox = *(volatile int*)&offsetX;
        r.left += ox;
        r.right += ox;
        r.top += oy;
        r.bottom += oy;
    }
        return r;
}
#pragma optimize("", on)
