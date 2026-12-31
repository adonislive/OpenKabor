#include "CTradeWnd.h"

// 0x00439f24 CTradeWnd_SetHisReadyTrade
// Mac (__ZN9CTradeWnd16SetHisReadyTradeEb), PPC (SetHisReadyTrade__9CTradeWndFb) and MMOBUGS's list (EQClasses.h:4626;
// EQClasses.cpp:2909) name it. Ours: UpdateTradeDisplay, an overload of UpdateTradeDisplay() 0x0043971d. It stores his
// ready state; when he is no longer ready, mine is cleared too (0x00439f12), else the window redraws. Callers: 0x004396a4,
// 0x004398b9, 0x00439933, 0x00439a99, 0x00439bcf, 0x00439cdc, 0x00439d48, 0x00439e9a, 0x00439f43, the handler 0x004e75e4.

void CTradeWnd::SetHisReadyTrade(bool val)   // 0x00439f24
{
    AcceptState = val;
    if (!val) {
        SetMyReadyTrade(0); // 0x00439f12
    } else {
        UpdateTradeDisplay(); // 0x0043971d
    }
}
