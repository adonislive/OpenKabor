#include "CEverQuest.h"
#include <string.h>  // memcpy (the real C runtime header)
extern int g_0x0079861c; // best guess: g_isZoneLoading
#include "EQ_CharSelS.h"
#include "CCharacterSelect.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
#include "Packets.h"   // PINFO, message 0x4047
#include "EQMisc.h"   // g_bNewUI
extern "C" char strings_EQGAMESENTCHECKSUM[];   // 0x00609390

// 0x004dd7a3 msg_send_characters
// PPC names it, msg_send_characters(connection_t*, ...); ours was msg_send_char_info (file CEverQuest_HandleWorldMessage_do_quit).
// Message 0x4047 (SendCharInfo), the character list.


extern "C" int __cdecl SendSpellChecksum();   // 0x004f2cf6
int __cdecl SendExeChecksum();   // definer's C++ declaration; 0x004f2ed0
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
extern "C" unsigned char g_0x008092d8;
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
// connection_close 0x0055eac0 (rdplib.h)

extern "C" void __cdecl msg_send_characters(int, int, PINFO* characterData)   // 0x004dd7a3; message 0x4047: the character list
{
    do {
        if (SendSpellChecksum() == 0) break;   // 0x004f2cf6
        if (SendExeChecksum() == 0) break;   // 0x004f2ed0
        {
            int one = 1;
            EQTRACE(one, strings_EQGAMESENTCHECKSUM);   // 0x00402314; 0x00609390
            memcpy(g_pEverQuest->CharNames[0], (char*)characterData, sizeof(PINFO));   // 0x654 bytes, the whole list into CEverQuest's copy at CharNames  // 0x005c6c50
            if (g_bNewUI != 0) {
                CCharacterSelect* cs = g_pCharacterSelect;
                if (cs != 0) {
                    cs->UpdateButtonNames(); // 0x0040f9c0
                    g_pCharacterSelect->SelectCharacter(0x3ea, one); // 0x0040f56d
                    goto done;
                }
            }
            {
                EQ_CharSelS* csS = g_pCharSelS;
                if (csS != 0) {
                    csS->SelectCharacter(0x3ea, one); // 0x0044965f
                }
            }
        done:
            g_0x0079861c = 0;
        }
        return;
    } while(0);

    fdebug(strings_EQGAMESENTCHECKSUM + 24);   // 0x00564b10; 0x006093a8
    {
        int one = 1;
        g_pEverQuest->Unknown38E48 = one;
        g_pEverQuest->GameState = 0xff;
        g_GameLoopExit = 0xca;
        g_pEverQuest->AbortRequested = one;
        if (g_world != 0) {
            connection_close((connection_t*)g_world, 0x3e8, 0, 0);   // 0x0055eac0
            g_world = 0;
        }
    }
}
