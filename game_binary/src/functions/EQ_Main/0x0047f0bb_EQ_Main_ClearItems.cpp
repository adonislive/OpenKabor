#include "EQPlayer.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x0047f0bb EQ_Main_ClearItems
extern "C" void __cdecl send_message(int*, int, char*, int, int);   // 0x0054e51a
#include "EQ_Main.h"
#pragma optimize("y", off)
void EQ_Main::ClearItems()   // 0x0047f0bb
{
    MerchantReady = 0;
    if(!g_pMerchant) return;
    if(MerchantCloseSent) return;
    MerchantCloseSent = 1;
    struct { short mercId; short selfId; } pkt;   // message 0x4037 (Mac MSG_MERCHANT_GOODBYE). Label: no record for it in Mac, Zeal, MMOBUGS or Server (Server's ShopEnd handler reads nothing); CMerchantWnd::Deactivate sends the same two ids
    EQPlayer* merc = g_pMerchant;
    pkt.mercId = (short)(merc)->SpawnId;
    EQPlayer* self = g_pSelf;  // 0x007f94cc
    pkt.selfId = (short)(self)->SpawnId;
    send_message((int*)&g_world, OP_ShopEnd, (char*)&pkt, 4, 1);   // 0x0054e51a
}
#pragma optimize("", on)
