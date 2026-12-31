#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <string.h>  // strlen, _stricmp (the real C runtime header)
// 0x004fd7dc /assist
// g_0x005e3224 is not a data pointer variable:
// 0x005e3224 is an IAT slot: the original is a __declspec(dllimport) call to
// WritePrivateProfileStringA, and c2 hoisted the import pointer into ESI
// because it is called twice (mov esi,[0x5e3224] once, `call esi` twice).
// That is a completely different IR shape than loading a global into a local.

extern "C" EQPlayer* __cdecl GetPlayerFromPartialName(char*);   // 0x0050820e
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" char g_0x005fb6b4;

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char*, const char*, const char*, const char*);


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // allowslashcommand 0x004f3cbb

class EQPlayer;   // Mac / PPC parameter type of do_assist
// 0x004fd7dc
void do_assist(EQPlayer* unused, char* targetName)
{
    struct { short pad; EntityId_Struct target; } assist;   // message 0x4200 in target; pad is a short the frame has before it
    EQPlayer* entity;
    int zero = 0;

    if (!allowslashcommand()) return;
    if (g_pMerchant != (EQPlayer*)zero) return;
    if (g_pGMSpawn != (EQPlayer*)zero) return;
    if (g_pBanker != (EQPlayer*)zero) return;

    if (strlen(targetName) > 0) {  // 0x005c69d0
        int r1 = _stricmp(targetName, g_pStringTable->getString(STR_ON, (bool*)(zero)));  // 0x007f9490; 0x005ca3d0; 0x00550efe
        const char* s1 = &g_0x005fb6b4;
        const char* s2 = "AttackOnAssist";   // 0x0060cd68
        const char* s4 = ".\\eqclient.ini";   // 0x005fb6d8
        if (r1 == 0) {
            attack_on_assist = 1;
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_AUTO_ATTACK_ON_ASSIST_IS_NOW_ON, 0)); // 0x007f9490; 0x00550efe
            WritePrivateProfileStringA(s1, s2, "TRUE", s4);   // 0x00603d60
        }
        if (_stricmp(targetName, g_pStringTable->getString(STR_OFF, 0)) == 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
            attack_on_assist = 0;
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_AUTO_ATTACK_ON_ASSIST_IS_NOW_OFF, 0)); // 0x007f9490; 0x00550efe
            WritePrivateProfileStringA(s1, s2, "FALSE", s4);   // 0x00603da4
        }
        g_pEverQuest->DoPercentConvert(targetName, 1); // 0x00538110
        entity = GetPlayerFromPartialName(targetName);   // 0x0050820e
        if (entity == 0) return;
        if (entity == g_pSelf) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_CANNOT_ASSIST_YOURSELF, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            return;
        }
        assist.target.entity_id = (short)(entity)->SpawnId;
        send_message((int)&g_world, OP_Assist, &assist.target, sizeof(assist.target), 1);   // 0x0054e51a
    } else {
        entity = g_pTarget;
        if (entity != (EQPlayer*)zero) {
            if (entity == g_pSelf) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_CANNOT_ASSIST_YOURSELF, 0), 0x111, 1); // 0x007f9490; 0x00550efe
                return;
            }
            assist.target.entity_id = (short)(entity)->SpawnId;
            send_message((int)&g_world, OP_Assist, &assist.target, sizeof(assist.target), 1);   // 0x0054e51a
        } else {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_MUST_TARGET_THE_PERSON_YOU, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_FORMAT_ASSIST_NAME, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        }
    }
}
