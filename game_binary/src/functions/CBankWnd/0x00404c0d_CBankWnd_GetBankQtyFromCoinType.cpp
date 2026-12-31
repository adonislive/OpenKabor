#include "CQuantityWnd.h"
#include "CInventoryWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CDisplay.h"
#include "CBankWnd.h"

// 0x00404c0d CBankWnd_GetBankQtyFromCoinType (75 bytes)
// MMOBUGS's list's name (EQClasses.h: long CBankWnd::GetBankQtyFromCoinType(int); the return stays int, the same 4 bytes);
// ours: GetBankCurrencyAmount (defined until as GetBankCurrencyAmount_impl, a free __stdcall function).
// It returns the bank's platinum, gold, silver or copper for coin type 0-3. eqgame calls it with this in ECX
// (ClickedMoneyButton 0x00404aec); the body does not use this. CBazaarWnd::GetQtyFromCoinType 0x00407acf is the
// same shape for the trade window.
int CBankWnd::GetBankQtyFromCoinType(int currencyIndex)   // 0x00404c0d
{
    switch (currencyIndex) {
    case 0: return g_pCharInfo->BankPlatinum;
    case 1: return g_pCharInfo->BankGold;
    case 2: return g_pCharInfo->BankSilver;
    case 3: return g_pCharInfo->BankCopper;
    default: return 0;
    }
}
