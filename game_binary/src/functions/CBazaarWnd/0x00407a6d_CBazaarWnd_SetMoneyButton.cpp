#include "CBazaarWnd.h"
#include "CButtonWnd.h"

// 0x00407a6d CBazaarWnd_SetMoneyButton
// Use the same pattern as UpdateButtons 0x00407700

#include <stdio.h>  // sprintf (the real C runtime header)

#include "CXStr.h"



#pragma optimize("y", off)
void CBazaarWnd::SetMoneyButton(int buttonIndex, int coinValue)   // 0x00407a6d
{
    char buf[32];
    sprintf(buf, (char*)"%d", coinValue);  // 0x005c5f6c; 0x005fb348
    Money[buttonIndex]->SetWindowTextA((const char*)buf);
    int totalCoinValue = GetPrice(); // 0x00407caf
    Price = totalCoinValue;
    if (totalCoinValue > 1000000000) {
        Price = 1000000000;
    }
    UpdateButtons(); // 0x00407700
}
#pragma optimize("y", on)
