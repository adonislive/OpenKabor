#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

// 0x004f91a1 /searchcorpse
// Approach v2: duplicate print_chat calls in both branches so PUSH IMM stringId stays per-branch

#include <string.h>  // strcpy (the real C runtime header)
extern "C" void __cdecl send_message(int world, int opcode, void* msg, int sz, int flag);   // 0x0054e51a
extern "C" char g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)



#include "StringTable.h"


#include "CEverQuest.h"
#include "Packets.h"   // searchCorpse

class EQPlayer;   // Mac / PPC parameter type of do_searchcorpse
// 0x004f91a1
void do_searchcorpse(EQPlayer* unused, char* corpseNamePtr)
{
    searchCorpse msg;

    if (g_pSelf->IsGameMaster != 0) {
        if (corpseNamePtr != 0 && *corpseNamePtr != 0) {
            strcpy(msg.corpsename, corpseNamePtr);  // 0x005c63c0
            msg.zoneid = 0;
            send_message((int)&g_world, OP_GMSearchCorpse, (char*)&msg, sizeof(msg), 1);   // 0x0054e51a
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SEARCHING_ZONES_FOR_CORPSE_OF_THAT, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        } else {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_SEARCHCORPSE_CHARACTERNAME, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        }
    }
}
