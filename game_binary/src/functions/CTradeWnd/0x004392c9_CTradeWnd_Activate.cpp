#include "CInventoryWnd.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CGiveWnd.h"
#include "CTradeWnd.h"

// 0x004392c9 CTradeWnd::Activate(EQPlayer*, bool)
// thiscall, ECX=this->ESI, callee-saved EBX, ESI. EBP frame. RET 8.
//
// c2.dll 8966 /O1 caches literal 1 in EBX via `push 1; pop ebx` (3B
// vs 5B for mov ebx,1) when there are 6+ literal `1` uses across the function:
// stores (`mov [m],ebx`/`mov [m],bl`), pushes (`push ebx` as call arg), and
// compares (`cmp [m],bl`). Discovery here came from misreading CXWnd::Show args
// as (0,0) — original disassembly showed `push ebx; push ebx` (=Show(1,1)),
// raising the use count from 4 to 6 and triggering the cache. Mirrors zero-cache
// rule Z1 (3+ stores) but with a higher threshold for the value 1 — matches
// (~4-5+ explicit pushes).

#include "CXWnd.h"
#include "EQPlayer.h"


#include "EQ_PC.h"
#include "EQMisc.h"   // g_WaitingForNPC
#include "Packets.h"   // TradeRequest_Struct, message 0x40E6 out
extern "C" int g_0x007d0258;
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void send_message(int, int, int, int, int);   // 0x0054e51a


void CTradeWnd::Activate(EQPlayer* player, bool dragging)   // 0x004392c9
{
    Init(); // 0x00439293
    g_pTradeTarget = player;
    g_pTarget = player;

    if (dragging) {
        if (g_pCharInfo->Inventory[0] != 0) {
            DropItemIntoTrade(); // 0x00439d48
        } else {
            DropMoneyIntoTrade(); // 0x00439e9a
        }
    } else if (player != 0) {
        TradeRequest_Struct pkt;   // message 0x40E6: ask this player to trade
        pkt.to_id = (short)player->SpawnId;
        pkt.from_id = (short)g_pSelf->SpawnId;
        send_message((int)&g_world, OP_TradeRequestAck, (int)&pkt, sizeof(pkt), 1);   // 0x0054e51a
    }

    g_WaitingForNPC = 1;
    UpdateTradeDisplay(); // 0x0043971d

    if (g_pTradeTarget != 0 && g_pTradeTarget->Type == 1 && dragging) {
        g_pGiveWnd->Activate();   // CGiveWnd::Activate
    } else {
        Show(1, 1); // 0x00572310
    }

    Activated = 1;
    InventoryWasOpen = g_pInventoryWnd->Activated;
    if (InventoryWasOpen == 0) {
        g_pInventoryWnd->Activate();   // CInventoryWnd::Activate
    }
}
