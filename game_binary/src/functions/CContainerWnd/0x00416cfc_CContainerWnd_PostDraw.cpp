#include "CXWndManager.h"
// 0x00416cfc CContainerWnd_PostDraw -- t30 -- volatile ONE-SHOT zero store keeps count=0 survival but non-volatile dec [mem]


#include "CXPoint.h"
#include "CXWnd.h"
#include "CContainerWnd.h"
#include "CInvSlotWnd.h"
#include "CInvSlot.h"

#pragma optimize("y", off)
// 0x00416cfc (was a non-virtual const PostDraw on a local CContainerWnd -- the real virtual, so the vtable slot reaches it)
int CContainerWnd::PostDraw() {
    if (((unsigned char)(g_pCXWndManager->GetKeyboardFlags() >> 2)) & 1) { // 0x00809db4; 0x0059e6f0
        if (IsNotFaded && IsMouseOver) {
            int count;
            *(volatile int*)&count = 0;   // the qualified store on purpose (measured: a plain store changes the code)
            int firstLeft = -1;
            int d2 = 0;
            CInvSlotWnd** slotWnd = (CInvSlotWnd**)((char*)&ContainerSlot + ((int)(char*)&d2 - (int)(char*)&d2));   // ContainerSlot[0]; the zero term on d2's address on purpose (measured: `= ContainerSlot` drops d2's stack slot and changes the code)
            count = 10;
            do {
                if (*slotWnd && (*slotWnd)->IsReallyVisible() &&
                    (*slotWnd)->InvSlot->Item != 0) {
                    CXRect* pr = &(*slotWnd)->GetScreenRect();
                    int left = pr->left;
                    int top = pr->top;
                    int right = pr->right;
                    if (firstLeft == -1)
                        firstLeft = left;
                    int x, y;
                    if (left == firstLeft) {
                        x = right - 5;
                        y = top + 2;
                    } else {
                        x = right - 5;
                        y = top + 0x16;
                    }
                    CXPoint pt(x, y);
                    (*slotWnd)->DrawTooltipAtPoint(pt);
                }
                slotWnd++;
            } while (--count);
        }
    }
    return 0;
}
#pragma optimize("", on)
