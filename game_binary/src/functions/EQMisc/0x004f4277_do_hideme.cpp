#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern int g_0x00798554; // g_isGMInvisible
// 0x004f4277 do_hideme
// Mac __Z9do_hidemeP8EQPlayerPc, PPC do_hideme__FP8EQPlayerPc; the old label was EQ::/hideme (no class EQ in our code).

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void send_message(int, int, void*, int, int);  // 0x0054e51a
class EQPlayer;
void __cdecl do_anonymous(EQPlayer* entity, char* commandParam);   // definer's C++ declaration; 0x004fc5d1


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

#include "Packets.h"   // spawnAppearance

class EQPlayer;   // Mac / PPC parameter type of do_hideme
// 0x004f4277
void do_hideme(EQPlayer*, char*)
{
    char messageBuffer[256];
    spawnAppearance appearanceData;

    if (g_pTarget == 0) {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_YOU_MUST_TARGET_A_PLAYER_TO_TURN, 0)); // 0x007f9490; 0x00550efe
        return;
    }

    g_pTarget->VisibilityState = 1 - g_pTarget->VisibilityState;

    if (g_pTarget->VisibilityState != 0) {
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_NOW_INVISIBLE), (char*)(g_pEverQuest->trimName(g_pTarget->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat(messageBuffer, 0xf, 1); // 0x00537f99
        do_anonymous(g_pTarget, "on");   // 0x004fc5d1; 0x006016e4
    } else {
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_NOW_VISIBLE), (char*)(g_pEverQuest->trimName(g_pTarget->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat(messageBuffer, 0xf, 1); // 0x00537f99
    }

    if (g_pTarget == g_pSelf) {
        g_0x00798554 = g_pTarget->VisibilityState;
        send_message((int)&g_world, OP_GMHideMe, &appearanceData, sizeof(appearanceData), 1);   // 0x0054e51a
    }

    appearanceData.spawn_id = (short)g_pTarget->SpawnId;
    appearanceData.type = 3;
    appearanceData.value = g_pTarget->VisibilityState;
    send_message((int)&g_world, OP_SpawnAppearance, &appearanceData, sizeof(appearanceData), 1);   // 0x0054e51a
}
