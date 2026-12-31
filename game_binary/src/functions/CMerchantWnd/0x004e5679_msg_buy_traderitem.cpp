#include "CMerchantWnd.h"
#include "Packets.h"   // bzrBuyMsg (message 0x4224 in), sell_msg
#include "EQPlayer.h"
extern "C" void* __cdecl memset(void*, int, unsigned int);

// 0x004e5679 msg_buy_traderitem
// PPC names it, msg_buy_traderitem(bzrBuyMsg*), the same record; ours was processMerchantPurchase (file
// CMerchantWnd_FinishBuyingItem, the member it calls, 0x00427ad6). Message 0x4224.
#pragma optimize("y", off)
void __cdecl msg_buy_traderitem(bzrBuyMsg* data)   // 0x004e5679; message 0x4224
{
    sell_msg pkt;
    memset(&pkt, 0, sizeof(pkt));
    pkt.merchant = data->bzr_merc_id;
    pkt.quantity = (int)data->quantity;
    pkt.value = data->ask_price;
    short spawnId = (short)g_pSelf->SpawnId;
    pkt.slot = data->slot;
    pkt.me = spawnId;
    g_pMerchantWnd->FinishBuyingItem(&pkt);   // 0x0063d664; 0x00427ad6 (was the stand-in CMerch_buy::FinishBuyingItem(MerchPkt*), MerchPkt is sell_msg)
}
#pragma optimize("y", on)
