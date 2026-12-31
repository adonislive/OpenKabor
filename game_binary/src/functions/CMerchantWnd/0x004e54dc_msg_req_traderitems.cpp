#include "CMerchantWnd.h"
#include "Packets.h"   // req_bzr_merchant
#include "EQPlayer.h"
#include "EQMisc.h"   // g_bNewUI

// 0x004e54dc msg_req_traderitems
// PPC names it, msg_req_traderitems(req_bzr_merchant*), the same record; ours was CMerchantWnd_Activate2. Message 0x4216
// (TraderShop).
extern "C" unsigned char g_0x008092d8;
extern "C" int g_0x007d0258;


void __cdecl msg_req_traderitems(req_bzr_merchant* msg)   // 0x004e54dc
{
    if (g_pMerchant)
        return;

    unsigned short entityId = msg->bzr_merc_id;
    EQPlayer* merchantEntity;
    if (entityId <= 0 || entityId >= 5000) {
        merchantEntity = 0;
    } else {
        merchantEntity = g_EntityArray[(unsigned int)entityId];
    }

    if (!g_bNewUI)
        return;
    if (!merchantEntity)
        return;

    if (!msg->ok) {
        g_WaitingForNPC = 0;
        return;
    }

    g_pMerchantWnd->Activate(merchantEntity, 1.0f);   // 0x0063d664; 0x00426f18
}
