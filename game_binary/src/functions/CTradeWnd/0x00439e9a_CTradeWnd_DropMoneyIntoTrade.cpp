#include "CDisplay.h"
#include "EQ_PC.h"

// 0x00439e9a CTradeWnd_DropMoneyIntoTrade
// thiscall, 0 stack args (plain RET). ECX=this->ESI.
// Same switch as ClickedMoneyButton 0x004396a4 but pushes type-1 twice


#include "CEverQuest.h"


#include "CTradeWnd.h"
void CTradeWnd::DropMoneyIntoTrade()   // 0x00439e9a
{
    char type = g_pDisplay->CursorMoneyType;
    if (type) {
        int money = 0;
        switch ((unsigned char)type) {
            case 1: money = g_pCharInfo->CursorPlatinum; break;
            case 2: money = g_pCharInfo->CursorGold; break;
            case 3: money = g_pCharInfo->CursorSilver; break;
            case 4: money = g_pCharInfo->CursorCopper; break;
        }
        int idx = (unsigned char)type - 1;
        g_pEverQuest->MoveMoney(0, 3, idx, idx, money, 0); // 0x00530fd3
        SetHisReadyTrade(0); // 0x00439f24
    }
}
