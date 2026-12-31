#include "CDisplay.h"
#include "CXWnd.h"
#include "CInventoryWnd.h"
#include "CXPoint.h"
#include "EQ_PC.h"
// 0x00421876 CInventoryWnd_ClickedMoneyButton
// Adapted from proven twin CBankWnd::ClickedMoneyButton (0x00404aec):
// join is the inner if-true (do_move:), THEN gotos into it, handleNeg is inner else.

#pragma optimize("y", off)


#include "CEverQuest.h"




#include "CQuantityWnd.h"
void CInventoryWnd::ClickedMoneyButton(int moneyType, int amount)   // 0x00421876
{
    int zero = 0;
    unsigned char unk41 = g_pDisplay->CursorMoneyType;
    int srcCont, dstCont, srcType;
    int value = zero;

    if (unk41) {
        srcCont = zero;
        dstCont = 1;
        srcType = unk41 - 1;
        switch (unk41) {
            case 1: value = g_pCharInfo->CursorPlatinum; break;
            case 2: value = g_pCharInfo->CursorGold; break;
            case 3: value = g_pCharInfo->CursorSilver; break;
            case 4: value = g_pCharInfo->CursorCopper; break;
        }
        goto do_move;
    } else {
        srcCont = 1;
        dstCont = zero;
        srcType = moneyType;
        value = amount;
        if (amount > -1) {
do_move:
            g_pEverQuest->MoveMoney(srcCont, dstCont, srcType, moneyType, value, zero); // 0x00530fd3
            UpdateMoneyDisplay(); // 0x004219dc
        } else {
            CXRect rect;
            MoneyButton = moneyType;
            dstCont = GetInventoryQtyFromCoinType(moneyType); // 0x00421991
            CXWnd* btn = (CXWnd*)Money[moneyType];
            if (btn != 0) {
                CXRect* r = &btn->GetClientRect();
                rect.left = r->left;
                rect.top = r->top;
                rect.right = r->right;
                rect.bottom = r->bottom;
            }
            CXPoint pt;
            pt = rect.CenterPoint();   // 0x00404d76
            g_pQuantityWnd->Activate(this, dstCont, dstCont, pt.x, pt.y, 1);   // 0x0063d658; 0x0042f28a
        }
    }
}
