#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

extern "C" void send_message(int world, int op, int data, int len, int flag);   // 0x0054e51a

class EQPlayer;   // Mac / PPC parameter type of do_duel
// 0x004fca55
void do_duel(EQPlayer*, char*)
{
    char buf[128];
    DuelChallenge_Struct duel;   // messages 0x40CF and 0x415D
    int zero = 0;

    if (g_pTarget == (EQPlayer*)zero || (char)g_pTarget->Type != 0) {
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString(STR_YOU_MUST_TARGET_A_PC_TO, (bool*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(zero))))))))))))))), 0x111, 1); // 0x007f9490; 0x00550efe
        return;
    }
    if (g_pTarget == g_pSelf) {
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString(STR_YOU_CANNOT_DUEL_YOURSELF, (bool*)(zero))), 0x111, 1); // 0x007f9490; 0x00550efe
        return;
    }
    if (g_InDuel != 0) {
        if (g_DuelTarget == (short)g_pTarget->SpawnId) {
            g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
                (int)g_pStringTable->getString(STR_BOTH_OF_YOU_HAVE_ACCEPTED_THE, (bool*)(zero))), 0xf, 1); // 0x007f9490; 0x00550efe
        } else {
            g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
                (int)g_pStringTable->getString(STR_DUEL_INPROGRESS, (bool*)(zero))), 0xf, 1); // 0x007f9490; 0x00550efe
        }
        return;
    }

    if ((short)g_DuelChallenger == (short)g_pTarget->SpawnId) {
        g_InDuel = 1;
        g_DuelTarget = (short)g_pTarget->SpawnId;
        build_token_string_PARAM((char*)((int)buf), (int)(STR_YOU_HAVE_ACCEPTED_S_CHALLENGE_TO), g_pTarget->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        g_pEverQuest->dsp_chat((char*)((int)buf), 0xf, 1); // 0x00537f99
        duel.duel_target_id = (short)g_pTarget->SpawnId;
        duel.duel_challenger_id = (short)g_pSelf->SpawnId;
        send_message((int)&g_world, OP_RequestDuel, (int)&duel, sizeof(duel), 1);   // 0x0054e51a
        send_message((int)&g_world, OP_DuelAccept, (int)&duel, sizeof(duel), 1);   // 0x0054e51a
        return;
    }

    if ((short)g_DuelChallenger != 0) {
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString(STR_YOU_MUST_DECLINE_YOUR_PENDING_DUEL, (bool*)(zero))), 0xf, 1); // 0x007f9490; 0x00550efe
        return;
    }

    g_DuelTarget = (short)g_pTarget->SpawnId;
    build_token_string_PARAM((char*)((int)buf), (int)(STR_YOU_HAVE_CHALLENGED_TO_DUEL_TO), g_pTarget->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat((char*)((int)buf), 0xf, 1); // 0x00537f99
    duel.duel_target_id = (short)g_pTarget->SpawnId;
    duel.duel_challenger_id = (short)g_pSelf->SpawnId;
    send_message((int)&g_world, OP_RequestDuel, (int)&duel, sizeof(duel), 1);   // 0x0054e51a
}
