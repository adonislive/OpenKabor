#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

// 0x004fc966 /decline
// Layout: duelActive at top, heading != 0 main code in middle, not-invited at bottom for tail-merge.

extern "C" int            g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World struct base

extern "C" void send_message(int, int, void*, int, int);   // 0x0054e51a

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


#include "Packets.h"   // cancelDuel

class EQPlayer;   // Mac / PPC parameter type of do_decline
// 0x004fc966
void do_decline(EQPlayer*, char*)
{
    int zero = 0;
    char messageBuffer[128];
    cancelDuel duelMsg;

    if (g_InDuel != (char)zero) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_CANNOT_DECLINE_NOW_IT_IS, (bool*)(zero)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }

    unsigned short heading = g_DuelChallenger;
    if (heading != (unsigned short)zero) {
        EQPlayer* target;
        if (heading > 0 && heading < 0x1388) {
            target = g_EntityArray[heading];
        } else {
            target = (EQPlayer*)zero;
        }

        if (target != (EQPlayer*)zero) {
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_DECLINE_S_INVITATION_TO_DUEL), target->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            g_pEverQuest->dsp_chat(messageBuffer, 0x111, 1); // 0x00537f99

            duelMsg.target = target->SpawnId;
            duelMsg.source = g_pSelf->SpawnId;
            duelMsg.reason = (unsigned char)zero;

            send_message((int)&g_world, OP_DuelResponse, &duelMsg, sizeof(duelMsg), 1);   // 0x0054e51a
        }

        g_DuelChallenger = (unsigned short)zero;
        return;
    }

    // not invited (placed at end so SIZEOPT tail-merges with duelActive branch)
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_NO_ONE_HAS_CHALLENGED_YOU_TO, (bool*)(zero)), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
}
