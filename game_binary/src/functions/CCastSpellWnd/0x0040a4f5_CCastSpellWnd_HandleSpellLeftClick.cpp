#include "CDisplay.h"
#include "CCursorAttachment.h"
#include "EQPlayer.h"
extern "C" int g_0x007d0254; // actionInProgress; C, decided for this address
#include "CSpellBookWnd.h"
#include "EQ_PC.h"
// 0x0040a4f5 CCastSpellWnd_HandleSpellLeftClick

extern "C" bool __cdecl IsValidSpellIndex(int);   // 0x004d79ea; IsValidSpellIndex (cdecl)



extern "C" int g_0x007d0258;  // statusEffect


#include "StringTable.h"

#include "CEverQuest.h"


// 0x0040a4f5 CCastSpellWnd::HandleSpellLeftClick
#include "CCastSpellWnd.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_WaitingForServerAck
void CCastSpellWnd::HandleSpellLeftClick(int gemSlot)   // 0x0040a4f5
{
    CCursorAttachment* cursor = g_pCursorAttachment;
    if (cursor->AttachType == 1) {
        g_pSpellBookWnd->BeginMemorize(cursor->Index, gemSlot, 0); // 0x00434a05
        return;
    }
    if (IsValidSpellIndex((int)g_pCharInfo->MemorizedSpell[gemSlot])) {   // 0x004d79ea
        EQPMInfo* actor = (EQPMInfo*)g_pSelf->ActorInfo;
        unsigned int timer = g_pDisplay->GameTimeMs;
        if (timer > actor->RecastTimeout[gemSlot]
            && timer > actor->FizzleTimeout
            && !IsValidSpellIndex((int)actor->CastingSpellId)) {   // 0x004d79ea
            if (g_WaitingForServerAck == 0 && g_WaitingForNPC == 0) {
                (g_pCharInfo->*(void (EQ_Character::*)(int, unsigned short, int, int))&EQ_Character::CastSpell)(gemSlot,   // 0x004c483b (definer: char (int, int, void**, short))
                    g_pCharInfo->MemorizedSpell[gemSlot], 0, -1);
            }
        } else {
            if (IsBardSongPlaying()) {   // 0x0040a74a
                g_pCharInfo->StopSpellCast2(0); // 0x004cb4e8
            } else {
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SPELL_NOT_RECOVERED, 0), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            }
        }
        RefreshSpellGemButtons(); // 0x0040a7d3
    }
}
