
// 0x00407caf CBazaarWnd_GetPrice (59B, RET 0, no SEH)
// MMOBUGS's list's name (EQClasses.h:817, unsigned long GetPrice(void)); ours: GetQtyFromCoinType(), an overload with no
// parameter. It returns the price in copper, ((pp * 10 + gp) * 10 + sp) * 10 + cp, from the four
// GetQtyFromCoinType(int) 0x00407acf calls; the return type stays int (ours). Callers: StoreSelectedPrice 0x004077f9,
// UpdatePriceButtons 0x004078ac, SetMoneyButton 0x00407a6d, WndNotification 0x00407e47.

// removed (eqgame /O1): #pragma optimize("t", on)


#include "CBazaarWnd.h"
int CBazaarWnd::GetPrice()   // 0x00407caf
{
    int result = GetQtyFromCoinType(0); // 0x00407acf
    int x = result * 5;
    result = x * 2 + GetQtyFromCoinType(1); // 0x00407acf
    x = result * 5;
    result = x * 2 + GetQtyFromCoinType(2); // 0x00407acf
    x = result * 5;
    result = x * 2 + GetQtyFromCoinType(3); // 0x00407acf
    return result;
}
