#include "EQ_PC.h"
#include "Packets.h"   // msgLimboMoney, message 0x41F9

// 0x004e250c msg_reset_pmoney
// PPC names it, msg_reset_pmoney(msgLimboMoney*), the same record; ours was msg_limbo_money (file UpdateSpellBookSettings).
// Message 0x41F9: it sets the player's money.

extern "C" void msg_reset_pmoney(msgLimboMoney* msg)   // 0x004e250c; message 0x41F9
{
    if (g_pCharInfo) {
        g_pCharInfo->Platinum = msg->plat;
        g_pCharInfo->Gold = msg->gold;
        g_pCharInfo->Silver = msg->silver;
        g_pCharInfo->Copper = msg->copper;
    }
}
