#include "CXWnd.h"
#include "CXPoint.h"
// 0x0041ecd9 CGiveWnd_PostDraw
// Standalone test (callgraph now correctly bounds this at 152 bytes)



#include "CXWndManager.h"




#include "CGiveWnd.h"
#include "CInvSlotWnd.h"
#include "CInvSlot.h"

// 0x0041ecd9 CGiveWnd_PostDraw (was the stand-in CGiveWnd_dwt::DrawWindowTooltips -- the real virtual PostDraw, so the vtable slot reaches it)
int CGiveWnd::PostDraw()   // 0x0041ecd9
{
    CXWndManager* mgr = g_pCXWndManager;   // 0x00809db4
    unsigned int flags = (unsigned int)mgr->GetKeyboardFlags();
    if ((((char)(flags >> 2)) & 1) != 0 && IsMouseOver != 0) {
        CXPoint pt;
        int lastX = -1;
        int walkIdx = 0;
        int n = 4;
        do {
            if (MyItemSlot[walkIdx] != 0 && (MyItemSlot[walkIdx])->IsReallyVisible() != 0 && (MyItemSlot[walkIdx])->InvSlot->Item != 0) {   // 0x00573c30
                CXRect* r = &(MyItemSlot[walkIdx])->GetScreenRect();   // 0x005751c0
                int left = r->left;
                int top = r->top;
                int right = r->right;
                if (lastX == -1) lastX = left;
                if (left == lastX) {
                    pt.x = right - 5;
                    pt.y = top + 2;
                } else {
                    pt.x = right - 5;
                    pt.y = top + 0x16;
                }
                (MyItemSlot[walkIdx])->DrawTooltipAtPoint(pt);   // 0x00574800
            }
            walkIdx++;
        } while (--n);
    }
    return 0;
}
