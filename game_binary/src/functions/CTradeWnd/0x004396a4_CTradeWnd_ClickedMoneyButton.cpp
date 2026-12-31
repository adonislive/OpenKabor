#include "CDisplay.h"
#include "EQ_PC.h"

// 0x004396a4 CTradeWnd_ClickedMoneyButton
// Mac (__ZN9CTradeWnd18ClickedMoneyButtonEi), PPC (ClickedMoneyButton__9CTradeWndFi) and MMOBUGS's list (EQClasses.h:4620;
// EQClasses.cpp:2873) name it. Ours: HandleCurrencyTrade. It moves the money on the cursor into the trade, then clears
// his ready state. Callers: WndNotification 0x004395a5 (my money buttons), CGiveWnd::WndNotification 0x0041ed71.
// thiscall, 1 stack arg (RET 4). ECX=this->ESI.
// Switch on currency type [0x7f9510]->0x41, get money from [0x7f94e8]+offset
// Call CEverQuest->MoveMoney, then this->SetHisReadyTrade(0)   (CEverQuest::MoveMoney 0x00530fd3, SetHisReadyTrade 0x00439f24)


#include "CEverQuest.h"


#include "CTradeWnd.h"
void CTradeWnd::ClickedMoneyButton(int param)   // 0x004396a4
{
    char type = g_pDisplay->CursorMoneyType;
    int money = 0;
    if (type) {
        int idx = (unsigned char)type - 1;
        switch ((unsigned char)type) {
            case 1: money = g_pCharInfo->CursorPlatinum; break;
            case 2: money = g_pCharInfo->CursorGold; break;
            case 3: money = g_pCharInfo->CursorSilver; break;
            case 4: money = g_pCharInfo->CursorCopper; break;
        }
        g_pEverQuest->MoveMoney(0, 3, idx, param, money, 0); // 0x00530fd3
        SetHisReadyTrade(0); // 0x00439f24
    }
}
