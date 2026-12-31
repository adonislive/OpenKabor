#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
// 0x00503057 EQMissile::HitActor

extern "C" bool __cdecl IsValidSpellIndex(int spellId);          // 0x004d79ea; IsValidSpellIndex

#include "CEverQuest.h"
#include "EQPMInfo.h"

#include "EQMissile.h"

void EQMissile::HitActor(T3D_tagACTORINSTANCE* actorInstance, unsigned char flag)
{
    char chatMessage[128];

    if (actorInstance == 0)
        return;
    EQPMInfo* owner = ActorInfo;
    if (owner->MissileFinished == 1)
        return;
    if (owner->Unknown300 == 0)
        return;
    if (ItemSkill != 9)
        return;

    int hitEntity = (int)g_pEntityList->is_player_actor(actorInstance); // 0x0050837b
    if (hitEntity == 0)
        return;

    EQPMInfo* actor = ((EQPlayer*)hitEntity)->ActorInfo;
    if (actor != 0) {
        EQPlayer* rider = actor->Rider;
        if (rider != 0)
            hitEntity = (int)rider;
    }

    if (!IsValidSpellIndex(DamageOrSpellId))   // 0x004d79ea
        return;

    int spellId = DamageOrSpellId;
    EQ_Spell* spellData;
    if (spellId < 0 || spellId >= 0xfa0)
        spellData = g_pSpellManager->DefaultSpell;
    else
        spellData = g_pSpellManager->Spells[spellId];

    if (spellData == 0)
        return;
    if (!spellData->SpellAffectIndex(0x4c)) // 0x004d79c8
        return;

    if (hitEntity == (int)g_pSelf) {
        strcpy(chatMessage, "You have triggered your sentinel.");  // 0x005c63c0; 0x0060e3d0
    } else {
        sprintf(chatMessage, "%s has triggered your sentinel.",  // 0x005c5f6c; 0x0060e3b0
                     g_pEverQuest->trimName(((EQPlayer*)hitEntity)->Name)); // 0x00537d39
    }
    g_pEverQuest->dsp_chat(chatMessage, 0x108, 1); // 0x00537f99
}
