#include "EQPlayer.h"
// 0x004cac8a EQ_Character_eqspa_locate_corpse
// this=EDI (/Ot), zero cache EBX, EBP holds 0x108

#include <string.h>  // strlen (the real C runtime header)



#include "StringTable.h"

#include "CEverQuest.h"

#include "EQ_Character.h"
#include "EQMisc.h"   // get_bearing 0x004f3777
#include "EQPMInfo.h"

void EQ_Character::eqspa_locate_corpse()
{
    int zero = 0;
    EQPlayer* corpse;

    if (g_pTarget != (EQPlayer*)zero) {
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString(STR_FINDING_TARGET_PLAYER_CORPSE, (bool*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(zero))))))))))))))), 0x108, 1); // 0x007f9490; 0x00550efe
        corpse = g_pEntityList;
        while (corpse != (EQPlayer*)zero) {
            char t = (char)(corpse)->Type;
            if (t == 2 || t == 3) {
                if (_strnicmp(g_pTarget->Name, corpse->Name,  // 0x005d6660
                                 ((int)strlen(g_pTarget->Name))) == zero) {  // 0x005c69d0
                    g_pTarget = corpse;
                    goto found;
                }
            }
            corpse = corpse->Next;
        }
        goto no_corpse;
    } else {
        corpse = (EQPlayer*)FindClosest(zero, -1, -1, -1);
    }

found:
    if (corpse != (EQPlayer*)zero) {
        g_pTarget = corpse;
        SpawnInfo->Heading =
            get_bearing(SpawnInfo->Y,
                         SpawnInfo->X,
                         corpse->Y,
                         corpse->X);
        EQPlayer* a = SpawnInfo;
        int n = (int)(a)->ActorInfo;
        if (n != zero) {
            n = (int)((EQPMInfo*)n)->Mount;
            if (n != zero) {
                ((EQPlayer*)n)->Heading = a->Heading;
            }
        }
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString(STR_SENSE_CORPSE_DIRECTION, (bool*)(zero))), 0x108, 1); // 0x007f9490; 0x00550efe
        return;
    }

no_corpse:
    if (g_pTarget != (EQPlayer*)zero) {
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString(STR_SENSE_CORPSE_NOT_NAME, (bool*)(zero))), 0x121, 1); // 0x007f9490; 0x00550efe
    } else {
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString(STR_SENSE_CORPSE_NONE, (bool*)(zero))), 0x121, 1); // 0x007f9490; 0x00550efe
    }
}
