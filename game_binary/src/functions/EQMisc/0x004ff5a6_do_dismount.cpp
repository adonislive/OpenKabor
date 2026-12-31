#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x004ff5a6 /dismount
// __cdecl (EQPlayer* force_dismount, char*); it reads only the first (Zeal calls it with 1). ESI = zero cache (callee-save).


#include "StringTable.h"
#include "EQ_Character.h"


#include "CEverQuest.h"
#include "EQPMInfo.h"




class EQPlayer;   // Mac / PPC parameter type of do_dismount
// 0x004ff5a6
void do_dismount(EQPlayer* force_dismount, char*)
{
    if (force_dismount != 0) {
        EQPMInfo* a = (EQPMInfo*)(g_pSelf)->ActorInfo;
        if (a != 0 && (int)a->Mount != 0) {
            char* msg = g_pStringTable->getString(STR_DISMOUNTING, 0); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat(msg); // 0x005380fd
            if (g_pCharInfo != 0) {
                _GAMEBUFFINFO* affect = g_pCharInfo->GetPCSpellAffect(0x71, 0); // 0x004c69fe
                g_pCharInfo->RemovePCAffect((int)(affect)); // 0x004cb0d4
            }
            g_pSelf->Dismount(); // 0x0051ff5f
            return;
        }
        char* msg2 = g_pStringTable->getString(STR_YOU_DO_NOT_HAVE_A_HORSE, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg2); // 0x005380fd
    }
}
