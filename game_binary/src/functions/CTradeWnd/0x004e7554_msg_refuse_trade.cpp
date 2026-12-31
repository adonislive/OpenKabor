#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // refuseTrade, message 0x40D6

// 0x004e7554 msg_refuse_trade

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

extern "C" void __cdecl msg_refuse_trade(refuseTrade* msg)   // 0x004e7554; message 0x40D6
{
    char messageBuffer[512];
    unsigned short playerId = msg->source;
    EQPlayer* entity;
    if (playerId <= 0 || playerId >= 5000) {
        entity = 0;
    } else {
        entity = g_EntityArray[playerId];
    }
    if (entity == 0)
        return;
    char tradeType = msg->reason;
    if (tradeType == 0x62) {
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TRADE_NOBODY), entity->Name, 0, 0, 0, 0, 0, 0, 0, 0);
    } else if (tradeType == 0x63) {
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TRADE_GROUP_ONLY), entity->Name, 0, 0, 0, 0, 0, 0, 0, 0);
    } else {
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TRADE_BUSY), entity->Name, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    g_pEverQuest->dsp_chat(messageBuffer, 0x111, 1); // 0x00537f99
}
