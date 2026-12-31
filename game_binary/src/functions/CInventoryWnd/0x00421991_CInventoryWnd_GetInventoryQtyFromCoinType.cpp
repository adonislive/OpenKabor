#include "EQ_PC.h"

// 0x00421991 CInventoryWnd_GetInventoryQtyFromCoinType
// MMOBUGS's list (EQClasses.h:2435, long (int); our int is the same size); Mac and PPC don't have it; ours:
// GetCurrencyAmount__. It returns the character's platinum, gold, silver or copper for coin type 0-3, else 0.
// Caller: ClickedMoneyButton 0x00421876.

#include "CInventoryWnd.h"
int CInventoryWnd::GetInventoryQtyFromCoinType(int currencyIndex)   // 0x00421991
{
    switch (currencyIndex) {
    case 0: return g_pCharInfo->Platinum;
    case 1: return g_pCharInfo->Gold;
    case 2: return g_pCharInfo->Silver;
    case 3: return g_pCharInfo->Copper;
    default: return 0;
    }
}
