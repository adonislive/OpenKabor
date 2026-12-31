#include "CTradeWnd.h"

// 0x00439f12 CTradeWnd_SetMyReadyTrade
// MMOBUGS's list's name only (EQClasses.h:4627, void SetMyReadyTrade(bool); EQClasses.cpp:2906); Mac and PPC have no
// such name. Ours: SetTradeAcceptState, labelled SetTradeReady. It stores my ready state and redraws. Callers:
// ClickedTradeButton 0x0043964e (1), SetHisReadyTrade 0x00439f24 (0).
// thiscall, 1 stack arg (RET 4). Sets [this+0x211] = arg, calls UpdateTradeDisplay


void CTradeWnd::SetMyReadyTrade(bool val)   // 0x00439f12
{
    DisplayState = val;
    UpdateTradeDisplay(); // 0x0043971d
}
