#include "CXPoint.h"
#include "CQuantityWnd.h"
#include "CBazaarWnd.h"
#include "CButtonWnd.h"
// 0x00407bf3 CBazaarWnd_ClickedMoneyButton __thiscall RET 8







#pragma optimize("y", off)
void CBazaarWnd::ClickedMoneyButton(int buttonIndex, int coinValue)   // 0x00407bf3
{
    int currentQuantity;
    CXRect* r;
    CXRect buttonBounds;
    int maxQuantity = 100;

    if (SelectedItem != 0) {
        if (coinValue > -1) {
            SetMoneyButton(buttonIndex, coinValue); // 0x00407a6d
        } else {
            if (buttonIndex == 0) {
                maxQuantity = 1000000;
            }
            MoneyButton = buttonIndex;
            currentQuantity = GetQtyFromCoinType(buttonIndex); // 0x00407acf
            r = &Money[buttonIndex]->GetClientRect();   // slot 54; the out rect is the frame's scratch after buttonBounds (as CBankWnd::ClickedMoneyButton)
            buttonBounds.left = r->left;
            buttonBounds.top = r->top;
            buttonBounds.right = r->right;
            buttonBounds.bottom = r->bottom;
            CXPoint pt;
            pt = buttonBounds.CenterPoint();   // 0x00404d76
            int x = pt.x;
            int y = pt.y;
            g_pQuantityWnd->Activate(this, maxQuantity, currentQuantity, x, y, 1);   // 0x0063d658; 0x0042f28a
        }
        UpdatePriceButtons(); // 0x004078ac
    }
}
#pragma optimize("y", on)
