#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x004fd688 /shield
// Twin: 0x004fd9a7 /target (same callee set, same patterns)

#include <string.h>  // strlen (the real C runtime header)
extern "C" EQPlayer* GetPlayerFromPartialName(char*);            // 0x0050820e
extern "C" void send_message(int, int, void*, int, int);  // 0x0054e51a; send_message/OpCode

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // allowslashcommand 0x004f3cbb

// Left on purpose (measured): the 0x424B message (2 bytes: the target's spawn id) kept at +2 of a 4-byte local, as the
// binary's frame has it; as a plain short local the object's first code section is 339 bytes, not 340. No record for 0x424B in Packets.h.
struct ShieldMsg { short pad; Shielding_Struct shield; };   // message 0x424B in shield; pad is a short the frame has before it

class EQPlayer;   // Mac / PPC parameter type of do_shield
// 0x004fd688
void do_shield(EQPlayer* self, char* commandArgs)
{
    ShieldMsg msg;
    EQPlayer* entity;

    if (allowslashcommand() == 0) return;
    if (g_pMerchant != 0) return;   // Merchant
    if (g_pGMSpawn != 0) return;   // GMSpawn
    if (g_pBanker != 0) return;   // Banker

    if (self->Class == CLASS_WARRIOR && self->Level >= 0x1e) {
        if (strlen(commandArgs) > 0) {  // 0x005c69d0
            g_pEverQuest->DoPercentConvert(commandArgs, 1); // 0x00538110
            entity = GetPlayerFromPartialName(commandArgs);   // 0x0050820e
            if (entity == 0) return;
            if (entity == g_pSelf) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_SHIELD_TARGET_LIVING, 0), 0x111, 1);   // 0x007f9490; 0x00550efe
                return;
            }
            msg.shield.target_id = (short)(entity)->SpawnId;
            send_message((int)&g_world, OP_Shielding, &msg.shield, sizeof(msg.shield), 1);   // 0x0054e51a
        } else {
            entity = g_pTarget;   // Target
            if (entity != 0) {
                if (entity == g_pSelf) {
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_YOU_CANNOT_SHIELD_YOURSELF, 0), 0x111, 1);   // 0x007f9490; 0x00550efe
                    return;
                }
                msg.shield.target_id = (short)(entity)->SpawnId;
                send_message((int)&g_world, OP_Shielding, &msg.shield, sizeof(msg.shield), 1);   // 0x0054e51a
            } else {
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_SHIELD_WITH_ANOTHER_CHARACTER, 0), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THIS_ABILITY_ALLOWS_YOU_TO_ACT, 0), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
                return;
            }
        }
    } else {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_THIS_ABILITY_IS_ONLY_AVAILABLE_TO, 0), 0x111, 1);   // 0x007f9490; 0x00550efe
    }
}
