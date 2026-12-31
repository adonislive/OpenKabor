
// 0x00439f43 CTradeWnd_SetHisMoney
// Mac (__ZN9CTradeWnd11SetHisMoneyEil), PPC (SetHisMoney__9CTradeWndFil) and MMOBUGS's list (EQClasses.h:4625;
// EQClasses.cpp:2912) name it. Ours: SetTradeMoneyAmount. It stores one coin of his money and clears his ready state.
// One caller: the message handler msg_trade_money 0x004e6f35, a free C function (ours called it CTradeWnd_SetHisMoney).

#include "CTradeWnd.h"
void CTradeWnd::SetHisMoney(int idx, int val)   // 0x00439f43
{
    HisMoneyAmount[idx] = val;
    SetHisReadyTrade(0); // 0x00439f24
}
