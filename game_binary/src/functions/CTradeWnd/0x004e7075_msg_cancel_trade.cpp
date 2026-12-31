#include "EQ_Main.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CTradeWnd.h"
#include "EQPlayer.h"
#include "Packets.h"   // CancelTrade_Struct, message 0x40DB
// 0x004e7075 msg_cancel_trade

extern "C" {
    // the 9 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern unsigned char g_0x008092d8;        // is_new_ui (CEverQuest_data.cpp)

}

#include "CEverQuest.h"

#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
       // StringTable_getString
struct VWnd_ct   { virtual void v0(); virtual void v1(); virtual void Activate(); };  // O_HSlider vf2


extern "C" void __cdecl msg_cancel_trade(CancelTrade_Struct* msg)   // 0x004e7075; message 0x40DB
{
    int zero = 0;
    char messageBuffer[512];

    if (g_bNewUI != 0) {
        if (g_pTradeWnd->Activated == 0)   // 0x0063d668
            return;
        unsigned short fromId = msg->fromid;
        if (fromId != g_pSelf->SpawnId) {
            EQPlayer* player;
            if (fromId <= 0 || fromId >= 5000)
                player = 0;
            else
                player = g_EntityArray[fromId];
            if (player != 0) {
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_HAS_CANCELLED_THE_TRADE), player->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
                g_pEverQuest->dsp_chat(messageBuffer, 0x111, 1); // 0x00537f99
            } else {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_TRADE_CANCELLED, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
            }
        } else {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_HAVE_CANCELLED_THE_TRADE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        }
        g_pTradeWnd->Deactivate();   // 0x0063d668
    } else {
        EQ_Main* eqMain = g_pEQMain;
        if (eqMain == 0)
            return;
        if (eqMain->TradeOpen == 0)
            return;
        EQ_HSlider2* wnd1 = g_pHSlider2;
        if (wnd1 != 0 && wnd1->Active != 0)
            ((VWnd_ct*)wnd1)->Activate();
        EQ_HSlider* wnd2 = g_pHSlider;
        if (wnd2 != 0 && wnd2->Active != 0) {
            wnd2->Cancelled = 1;
            g_pHSlider->Deactivate();
        }
        unsigned short partnerId = msg->fromid;
        if (partnerId != g_pSelf->SpawnId) {
            EQPlayer* spawnPtr;
            if (partnerId <= 0 || partnerId >= 5000)
                spawnPtr = 0;
            else
                spawnPtr = g_EntityArray[partnerId];
            if (spawnPtr != 0) {
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_HAS_CANCELLED_THE_TRADE), spawnPtr->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
                g_pEverQuest->dsp_chat(messageBuffer, 0x111, 1); // 0x00537f99
            } else {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_TRADE_CANCELLED, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
            }
        } else {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_HAVE_CANCELLED_THE_TRADE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        }
        g_pEQMain->cancelTrade(); // 0x00470ee3
    }
}
