// 0x0040495c CBankWnd_PostDraw
// Recipe from solved twin CGiveWnd_PostDraw @ 0x0041ecd9 (same 152B shape):
// rect buffer is int buf[6] -> buf[0..3]=rect, buf[4]=dead phantom, buf[5]=loop counter.
// *(__int64*)&buf[4]=0 zeroes both extra slots (and [ebp-8],0 / and [ebp-4],0); counter is an
// array element of the address-escaped buf -> lives in memory [ebp-4], leaving EBX free.


#include "CXWndManager.h"




#pragma optimize("y", off)
// 0x0040495c CBankWnd_PostDraw
#include "CBankWnd.h"
#include "CInvSlotWnd.h"
#include "CInvSlot.h"
#include "CXWnd.h"
#include "CXPoint.h"
int CBankWnd::PostDraw()   // 0x0040495c
{
    CXWndManager* mgr = g_pCXWndManager;   // 0x00809db4
    unsigned int flags = (unsigned int)mgr->GetKeyboardFlags();
    if ((((char)(flags >> 2)) & 1) != 0 && IsMouseOver != 0) {
        CXPoint pt;
        int lastX = -1;
        int walkIdx = 0;
        int n = 8;
        do {
            if (BankSlot[walkIdx] != 0 && BankSlot[walkIdx]->IsReallyVisible() != 0 && BankSlot[walkIdx]->InvSlot->Item != 0) {   // 0x00573c30
                CXRect* r = &BankSlot[walkIdx]->GetScreenRect();   // 0x005751c0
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
                BankSlot[walkIdx]->DrawTooltipAtPoint(pt);   // 0x00574800
            }
            walkIdx++;
        } while (--n);
    }
    return 0;
}
