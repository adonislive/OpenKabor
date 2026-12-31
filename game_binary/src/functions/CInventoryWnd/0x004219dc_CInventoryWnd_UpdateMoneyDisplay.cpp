#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CInventoryWnd.h"
#include "CButtonWnd.h"
// 0x004219dc CInventoryWnd_UpdateMoneyDisplay
// Mac (__ZN13CInventoryWnd18UpdateMoneyDisplayEv), PPC (UpdateMoneyDisplay__13CInventoryWndFv) and MMOBUGS's list
// (EQClasses.h:2439); ours: UpdateCurrencyDisplays. It writes the four money amounts into the money buttons. Callers:
// Activate 0x004214aa, OnProcessFrame 0x00421570, ClickedMoneyButton 0x00421876.
// Twin: 0x0042f54f CQuantityWnd_UpdateEditWndFromSlider (sprintf + SetEditable via CXStr)
// Pattern: 4x { sprintf(buf, "%d", CharInfo->currency[i]); if (moneyButtons[i]) moneyButtons[i]->SetEditable(buf); }


#include "CXStr.h"



#pragma optimize("s", on)
void CInventoryWnd::UpdateMoneyDisplay()   // 0x004219dc
{
    char buf[0x100];

    sprintf(buf, "%d", g_pCharInfo->Platinum);  // 0x005c5f6c; 0x005fb348
    if (Money[0]) Money[0]->SetWindowTextA(buf);   // slot 59

    sprintf(buf, "%d", g_pCharInfo->Gold);  // 0x005c5f6c; 0x005fb348
    if (Money[1]) Money[1]->SetWindowTextA(buf);   // slot 59

    sprintf(buf, "%d", g_pCharInfo->Silver);  // 0x005c5f6c; 0x005fb348
    if (Money[2]) Money[2]->SetWindowTextA(buf);   // slot 59

    sprintf(buf, "%d", g_pCharInfo->Copper);  // 0x005c5f6c; 0x005fb348
    if (Money[3]) Money[3]->SetWindowTextA(buf);   // slot 59
}
#pragma optimize("", on)
