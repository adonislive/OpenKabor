#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x00439600 CTradeWnd_ClickedCancelButton
// thiscall, 0 stack args. ECX=this. EBP frame.
// If [0x7f94c8] (trade target) != 0:
//   Build 4-byte struct from two words at [target+0x94] and [other+0x94]
//   send_message(0x7952fc, 0x40db, &buf, 4, 1)
// Else:
//   call virtual Deactivate (vtable[0x88])

extern "C" void __cdecl send_message(int, int, void*, int, int); // 0x0054e51a; send_message



#include "CTradeWnd.h"
#include "Packets.h"   // CancelTrade_Struct, message 0x40DB out
void CTradeWnd::ClickedCancelButton()   // 0x00439600
{
    EQPlayer* mySpawn = g_pTradeTarget;
    if (mySpawn) {
        CancelTrade_Struct buf;   // message 0x40DB: cancel the trade (the partner's id in fromid, ours in action)
        buf.fromid = (short)mySpawn->SpawnId;
        buf.action = (short)g_pSelf->SpawnId;
        send_message((int)&g_world, OP_CancelTrade, &buf, sizeof(buf), 1);   // 0x0054e51a
    } else {
        Deactivate();
    }
}
