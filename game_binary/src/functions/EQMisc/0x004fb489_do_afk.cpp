#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x004fb489 do_afk
// Mac __Z6do_afkP8EQPlayerPc, PPC do_afk__FP8EQPlayerPc; the old label was EQ::/afk (no class EQ in our code).

#include <string.h>  // strcpy, strlen (the real C runtime header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" int  __cdecl UTF8_strnicmp(char* a, char* b, int n);   // 0x00555db4; UTF8_strnicmp
extern "C" void __cdecl send_message(int world, int opcode, void* data, int size, int flag);  // 0x0054e51a


#include "StringTable.h"

#include "CEverQuest.h"

#include "Packets.h"   // spawnAppearance
#include "EQMisc.h"   // g_AFKMessage
extern "C" char strings_SNOWCLOUD[];   // 0x0060cb64 (the block; uses below at offsets into it)

class EQPlayer;   // Mac / PPC parameter type of do_afk
// 0x004fb489
void do_afk(EQPlayer* player, char* afk_message)
{
    spawnAppearance appearanceData;

    if (UTF8_strnicmp(afk_message, g_pStringTable->getString(STR_OFF, 0), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_pSelf->SetAfk(0); // 0x00509951
        g_AFKMessage[0] = 0;
    } else if (strlen(afk_message) > 0) {  // 0x005c69d0
        g_pSelf->SetAfk(1); // 0x00509951
        if (strlen(afk_message) < 0x100) {  // 0x005c69d0
            strcpy(g_AFKMessage, afk_message);  // 0x005c63c0
        }
    } else {
        g_pSelf->SetAfk(1 - g_pSelf->IsAwayFromKeyboard); // 0x00509951
        g_AFKMessage[0] = 0;
    }
    if (g_pSelf->IsAwayFromKeyboard != 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_NOW_A_F_K, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->ChatServerMessage(strings_SNOWCLOUD + 52); // 0x00524de9; 0x0060cb98
    } else {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_A_F, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->ChatServerMessage(strings_SNOWCLOUD + 36); // 0x00524de9; 0x0060cb88
    }
    appearanceData.type = 0x18;
    appearanceData.spawn_id = (short)g_pSelf->SpawnId;
    appearanceData.value = g_pSelf->IsAwayFromKeyboard;
    send_message((int)&g_world, OP_SpawnAppearance, &appearanceData, sizeof(appearanceData), 1);   // 0x0054e51a
}
