#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"

// 0x0040a74a CCastSpellWnd_IsBardSongPlaying
// MMOBUGS's list's name (EQClasses.h:1028, bool IsBardSongPlaying(void)); Zeal at this address: bool __cdecl(),
// IsPlayerABardAndSingingASong (game_functions.h:63). Ours: IsBardCastingSpell, a free C function. It is true when
// the player is a bard casting a valid song. An ordinary member: MMOBUGS's list marks this class's statics, and
// not this one; both callers call it with this in ECX, and the body doesn't use this. Zeal's wrapper type,
// bool __cdecl(), has no this. The return type stays char (ours).
// Callers: HandleSpellLeftClick 0x0040a4f5, ForgetMemorizedSpell 0x0040a662.
extern "C" bool __cdecl IsValidSpellIndex(int);   // 0x004d79ea

#include "EQ_Character.h"
#include "EQPMInfo.h"
#include "CCastSpellWnd.h"

char CCastSpellWnd::IsBardSongPlaying() {   // 0x0040a74a
    EQ_PC* ci = g_pCharInfo;
    if(ci) {
        EQPlayer* self = g_pSelf;
        if(self) {
            EQPMInfo* actor = self->ActorInfo;
            if(actor) {
                if((char)(ci)->Class == CLASS_BARD) {
                    if(IsValidSpellIndex((int)(actor)->CastingSpellId)) {   // 0x004d79ea
                        int spId = (int)g_pSelf->ActorInfo->CastingSpellId;
                        EQ_Spell* spell;
                        if(spId >= 0 && spId < 4000)
                            spell = g_pSpellManager->Spells[spId];
                        else
                            spell = g_pSpellManager->DefaultSpell;
                        if(g_pCharInfo->BardCastBard(spell, (unsigned char)(char)g_pCharInfo->Class)) // 0x004c61f1
                            return 1;
                    }
                }
            }
        }
    }
    return 0;
}
