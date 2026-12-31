#include "EQPlayer.h"
extern int g_0x00799784; // some state

// 0x00439902 CTradeWnd_CompleteTrade
// thiscall, 0 stack args. ECX=this->ESI.
// Calls SavePC(0, 1, 0x10) via ECX=[0x809478], sets global=9, clears global, calls virtual Deactivate

#include "CEverQuest.h"


#include "CTradeWnd.h"
void CTradeWnd::CompleteTrade()   // 0x00439902
{
    g_0x00799784 = 9;
    g_pEverQuest->SavePC(0, 1, 0x10); // 0x00535eca
    g_pTradeTarget = 0;
    Deactivate();
}
