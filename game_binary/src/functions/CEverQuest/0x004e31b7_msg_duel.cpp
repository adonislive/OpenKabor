#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "Packets.h"   // DuelChallenge_Struct, message 0x40CF in; cancelDuel, 0x40D0 out
// 0x004e31b7 msg_duel  t77: branchA NESTED to match the ORIGINAL asm control flow exactly --
// if(curHdg==member) PATH1; else if(curHdg!=0) RESP2; else { if(g_tgtHdg==0) PATH2; else if(g_tgtHdg==member)
// return; else RESP2 }. RESP2 duplicated (orig merges the two). Plain ESI, NO decoupler, NO name-trick.
// Hypothesis: the nested member use-pattern declines the sizeopt peephole hoist (0x10791f04) that the flat
// form takes -> branchA member 66 8b 86 94 (AX) un-hoisted byte-free.
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" void __cdecl send_message(void*, int, void*, int, int);   // 0x0054e51a
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

void __cdecl msg_duel(DuelChallenge_Struct* msg)   // 0x004e31b7; message 0x40CF
{
    char chatMessage[512];
    cancelDuel response;
    unsigned short spawnId = msg->duel_challenger_id;
    EQPlayer* targetPlayerPtr;
    if (spawnId <= 0 || spawnId >= 0x1388)
        targetPlayerPtr = 0;
    else
        targetPlayerPtr = g_EntityArray[spawnId];
    if (targetPlayerPtr == 0)
        return;
    char* name = targetPlayerPtr->Name;
    if (g_pEverQuest->BeingIgnored(name) != 0) { // 0x0053767e
        response.target = targetPlayerPtr->SpawnId;
        response.source = g_pSelf->SpawnId;
        response.reason = 0;
        send_message(&g_world, OP_DuelResponse, &response, 6, 1);   // 0x0054e51a
    } else if (g_InDuel != 0) {
        unsigned short targetSpawnId = targetPlayerPtr->SpawnId;
        if ((unsigned short)g_DuelTarget == targetSpawnId)
            return;
        response.target = targetSpawnId;
        response.source = g_pSelf->SpawnId;
        response.reason = 1;
        send_message(&g_world, OP_DuelResponse, &response, 6, 1);   // 0x0054e51a
    } else {
        unsigned short targetSpawnId = targetPlayerPtr->SpawnId;
        if ((unsigned short)g_DuelTarget == targetSpawnId) {
            g_DuelChallenger = targetSpawnId;
            g_InDuel = 1;
            build_token_string_PARAM((char*)(chatMessage), (int)(STR_HAS_ACCEPTED_YOUR_CHALLENGE_TO_DUEL), name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(chatMessage, 0xf, 1); // 0x00537f99
        } else if ((unsigned short)g_DuelTarget != 0) {
            response.target = targetSpawnId;
            response.source = g_pSelf->SpawnId;
            response.reason = 2;
            send_message(&g_world, OP_DuelResponse, &response, 6, 1);   // 0x0054e51a
        } else {
            if (g_DuelChallenger == 0) {
                g_DuelChallenger = targetSpawnId;
                build_token_string_PARAM((char*)(chatMessage), (int)(STR_HAS_CHALLENGED_YOU_TO_DUEL_TO), name, 0, 0, 0, 0, 0, 0, 0, 0);
                g_pEverQuest->dsp_chat(chatMessage, 0xf, 1); // 0x00537f99
            } else if (g_DuelChallenger == targetSpawnId) {
                ;
            } else {
                response.target = targetSpawnId;
                response.source = g_pSelf->SpawnId;
                response.reason = 2;
                send_message(&g_world, OP_DuelResponse, &response, 6, 1);   // 0x0054e51a
            }
        }
    }
}
