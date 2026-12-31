// 0x0043948e CTradeWnd_PostDraw
// thiscall, 0 stack args. EBP frame. Returns 0.
// Recipe mirrored from solved twin 0x0041ecd9 CGiveWnd_PostDraw (byte-identical 152B).



#include "CXWndManager.h"




// 0x0043948e CTradeWnd_PostDraw
#include "CTradeWnd.h"
#include "CInvSlotWnd.h"
#include "CInvSlot.h"
#include "CXWnd.h"
#include "CXPoint.h"
int CTradeWnd::PostDraw()   // 0x0043948e
{
    CXWndManager* mgr = g_pCXWndManager;   // 0x00809db4
    unsigned int flags = (unsigned int)mgr->GetKeyboardFlags();
    if ((((char)(flags >> 2)) & 1) != 0 && IsMouseOver != 0) {
        CXPoint pt;
        int lastX = -1;
        int walkIdx = 0;
        int n = 16;
        do {
            if (TradeSlot[walkIdx] != 0 && (TradeSlot[walkIdx])->IsReallyVisible() != 0 && (TradeSlot[walkIdx])->InvSlot->Item != 0) {   // 0x00573c30
                CXRect* r = &(TradeSlot[walkIdx])->GetScreenRect();   // 0x005751c0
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
                (TradeSlot[walkIdx])->DrawTooltipAtPoint(pt);   // 0x00574800
            }
            walkIdx++;
        } while (--n);
    }
    return 0;
}
