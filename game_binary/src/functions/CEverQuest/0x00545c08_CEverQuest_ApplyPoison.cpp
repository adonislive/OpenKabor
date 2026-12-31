#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern int g_0x00798604; // best guess: g_poisonEffectTimer
extern int g_0x00798608; // best guess: g_activePoisonEffect
extern "C" int g_0x00798738; // best guess: CampingInProgress (the C name 0x00530829 defines -- SH)
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address

// 0x00545c08 CEverQuest::ApplyPoison
// Mac __ZN10CEverQuest11ApplyPoisonEm, PPC ApplyPoison__10CEverQuestFUl; the old label and file name were CEverQues_ApplyPoison.
// Three separate StringTable::getString 0x00550efe and CEverQuest::dsp_chat 0x005380fd calls (immediate pushes; the compiler tail-merges
// them).

extern "C" int g_0x007d0258;


#include "StringTable.h"

#include "CEverQuest.h"

#include "EQ_Character.h"
#include "EQMisc.h"   // g_WaitingForServerAck
void CEverQuest::ApplyPoison(unsigned long poisonItemId)   // 0x00545c08
{
    if (g_pCharInfo->HasSkill(SKILL_APPLY_POISON) != 0) { // 0x004b9f08
        EQPlayer* p = g_pSelf;
        if (p->StandingState == 0x64) {
            p->ChangeStance(0x6e); // 0x0050be3c
            p = g_pSelf;
        }
        if (p->StandingState != 0x6e) {
            char* msg = g_pStringTable->getString(STR_YOU_MUST_BE_SITTING_TO_APPLY, 0); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat(msg); // 0x005380fd
            return;
        }
        int zero = 0;
        if (g_0x00798604 != zero) return;
        if (g_CampingInProgress != zero) return;   // 0x00798738
        if (g_WaitingForNPC != zero) return;
        if (g_WaitingForServerAck != zero) return;
        g_0x00798604 = g_pDisplay->GameTimeMs;
        g_0x00798608 = poisonItemId;
        char* msg = g_pStringTable->getString(STR_YOU_BEGIN_APPLYING_THE_POISON, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        return;
    }
    char* msg = g_pStringTable->getString(STR_YOU_HAVE_NO_SKILL_IN_THE, 0); // 0x007f9490; 0x00550efe
    g_pEverQuest->dsp_chat(msg); // 0x005380fd
}
