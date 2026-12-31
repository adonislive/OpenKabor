#include "CTradeWnd.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQPlayer.h"

// 0x0043964e CTradeWnd_ClickedTradeButton
// thiscall, 0 stack args. ECX=this. EBP frame.
// If trade target exists and this->tradeReady is 0:
//   Call SetMyReadyTrade(1), build msg, send_message   (SetMyReadyTrade 0x00439f12, send_message 0x0054e51a)

extern "C" void __cdecl send_message(int, int, void*, int, int); // 0x0054e51a; send_message



void CTradeWnd::ClickedTradeButton()   // 0x0043964e
{
    if (g_pTradeTarget) {
        if (!DisplayState) {
            SetMyReadyTrade(1); // 0x00439f12
            _readyTrade buf;   // message 0x40DA: Packets.h's _readyTrade (PPC's name, Mac's table), read by msg_ready_trade 0x004e75e4: the trade partner's spawn id, our ready byte
            buf.flag = DisplayState;
            buf.id = (short)g_pTradeTarget->SpawnId;
            send_message((int)&g_world, OP_TradeAcceptClick, (char*)&buf, 4, 1);   // 0x0054e51a
        }
    }
}
