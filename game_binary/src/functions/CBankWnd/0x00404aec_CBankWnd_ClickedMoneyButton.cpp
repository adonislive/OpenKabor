#include "CBankWnd.h"
#include "CButtonWnd.h"
#include "CXPoint.h"
#include "EQ_PC.h"
// 0x00404aec CBankWnd::ClickedMoneyButton (289 bytes)
// SOLVED structure: CenterPoint buffer = struct {cpx; srcCont} (high half = srcCont@[ebp-4]),
// unused(char[8]) -> bottom zone [ebp-0x10]; x reuses the pointer's eax (survivor copy q forces
// the mov ecx,eax cache). Callees named g_0x<addr> for deterministic resolution.

#include "CDisplay.h"

struct CXPoint;
#include "CEverQuest.h"

#include "CQuantityWnd.h"
void CBankWnd::ClickedMoneyButton(int index, int amount)   // 0x00404aec
{
    int zero = 0;
    unsigned char mod = g_pDisplay->CursorMoneyType;
    int srcCont, dstCont, srcType;
    int value = zero;
    if (mod) {
        srcCont = zero;
        dstCont = 2;
        srcType = mod - 1;
        switch (mod) {
            case 1: value = g_pCharInfo->CursorPlatinum; break;
            case 2: value = g_pCharInfo->CursorGold; break;
            case 3: value = g_pCharInfo->CursorSilver; break;
            case 4: value = g_pCharInfo->CursorCopper; break;
        }
        goto do_move;
    } else {
        srcCont = 2;
        dstCont = zero;
        srcType = index;
        value = amount;
        if (amount > -1) {
do_move:
            g_pEverQuest->MoveMoney(srcCont, dstCont, srcType, index, value, zero); // 0x00530fd3
            UpdateMoneyDisplay(); // 0x00404c58
        } else {
            CXRect rect;
            SelectedMoneyType = index;
            dstCont = GetBankQtyFromCoinType(index);   // 0x00404c0d
            int y, x;
            CButtonWnd* btn = Money[index];
            if (!btn) {
                x = zero; y = zero;
            } else {
                CXRect* r = &btn->GetClientRect();   // slot 54
                rect.left = r->left; rect.top = r->top; rect.right = r->right; rect.bottom = r->bottom;
                CXPoint pt;
                pt = rect.CenterPoint();   // 0x00404d76
                x = pt.x; y = pt.y;
            }
            g_pQuantityWnd->Activate(this, dstCont, dstCont, x, y, 1);   // 0x0063d658; 0x0042f28a
        }
    }
}
