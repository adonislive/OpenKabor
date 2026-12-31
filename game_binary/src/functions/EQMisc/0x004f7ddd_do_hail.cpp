#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names

// 0x004f7ddd /hail
// __cdecl, slash command handler

#include <string.h>  // strcpy (the real C runtime header)

int __cdecl CastRay(EQPlayer* sourceEntity, float targetY, float targetX, float targetZ);   // definer's C++ declaration; 0x004f20db


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


extern "C" void __cdecl do_hail(EQPlayer* unused, char* unusedText)   // 0x004f7ddd
{
    int zero = 0;
    char* msg = g_pStringTable->getString(STR_HAIL_COMMAND, (bool*)(zero)); // 0x007f9490; 0x00550efe
    strcpy(g_pEverQuest->InputBuffer, msg);  // 0x005c63c0

    if (g_pTarget != (EQPlayer*)zero) {
        EQPlayer* tgt = g_pTarget;
        unsigned short race = tgt->Race;
        float z = tgt->Z;
        if (race == RACE_HALFLING || race == RACE_GNOME || race == RACE_DWARF) {
            z = z + 1.0f;
        }
        if (CastRay(g_pSelf, tgt->Y, tgt->X, z) != zero) {   // 0x004f20db
            build_token_string_PARAM(g_pEverQuest->InputBuffer, (int)(STR_HAIL), (char*)(g_pEverQuest->trimName(g_pTarget->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
        }
    }
    g_pEverQuest->send_chat(); // 0x0053859a
    g_pEverQuest->InputBuffer[0] = (char)zero;
}
