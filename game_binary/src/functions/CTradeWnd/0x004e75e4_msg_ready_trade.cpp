#include "CTradeWnd.h"
#include "Packets.h"   // _readyTrade, message 0x40DA

// 0x004e75e4 msg_ready_trade
// PPC names it, msg_ready_trade(_readyTrade*); ours was CTradeWnd_SetTradeReadyState. Message 0x40DA (TradeAcceptClick):
// the ready byte at +2.
// __cdecl, 1 stack param (packet ptr). RET (no stack cleanup).
// Checks [0x8092d8] (is_trading), reads byte at [param+2] to decide action.
// If trading: calls 0x439f24 (UpdateTradeDisplay?) with arg based on [param+2]
// If not trading: checks g_pEQMain, sets its TradeAcceptedOther (while TradeOpen)

extern "C" unsigned char g_0x008092d8;       // is_trading flag
#include "EQ_Main.h"
#include "EQMisc.h"   // g_bNewUI


// message 0x40DA (Server's TradeAcceptClick, which forwards the 4 bytes unchanged): the record is _readyTrade (Packets.h), PPC's
// name and Mac's table. Our senders (CTradeWnd::ClickedTradeButton 0x0043964e, EQ_Main::ProcessButton 0x00471a6a and
// 0x00476f70) put the partner's spawn id in id and the ready byte in flag; this handler reads only flag.
extern "C" void __cdecl msg_ready_trade(_readyTrade* msg)   // 0x004e75e4
{
    if (g_bNewUI) {
        unsigned char readyState = msg->flag;
        if (readyState) {
            g_pTradeWnd->SetHisReadyTrade(1); // 0x00439f24
        } else {
            g_pTradeWnd->SetHisReadyTrade(0); // 0x00439f24
        }
    } else {
        EQ_Main* eqMain = g_pEQMain;
        if (eqMain) {
            if (eqMain->TradeOpen) {
                unsigned char readyState = msg->flag;
                eqMain->TradeAcceptedOther = readyState;
            }
        }
    }
}
