// 0x00407700 CBazaarWnd_UpdateButtons
// Mac's, PPC's and MMOBUGS's list's name; ours: UpdateCoinDisplayButtons. It writes Price's platinum, gold, silver and
// copper into the four Money buttons. Callers: Activate 0x00407550, SelectBazaarSlotItem 0x004079c5,
// SetMoneyButton 0x00407a6d, WndNotification 0x00407e47.
#include <stdio.h>  // sprintf (the real C runtime header)

#include "CXStr.h"



#pragma optimize("y", off)
#include "CBazaarWnd.h"
#include "CButtonWnd.h"
void CBazaarWnd::UpdateButtons()   // 0x00407700
{
    char buf[32];
    unsigned int price = Price;
    char* fmt = (char*)"%d";   // 0x005fb348

    int plat = price / 1000;
    sprintf(buf, fmt, plat);  // 0x005c5f6c
    Money[0]->SetWindowTextA((const char*)buf);

    int gold = (price % 1000) / 100;
    sprintf(buf, fmt, gold);  // 0x005c5f6c
    Money[1]->SetWindowTextA((const char*)buf);

    int silver = (price % 100) / 10;
    sprintf(buf, fmt, silver);  // 0x005c5f6c
    Money[2]->SetWindowTextA((const char*)buf);

    int copper = price % 10;
    sprintf(buf, fmt, copper);  // 0x005c5f6c
    Money[3]->SetWindowTextA((const char*)buf);
}
#pragma optimize("y", on)
