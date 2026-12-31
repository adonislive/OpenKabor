#include "CDisplay.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // strcpy, strcat (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" SpellEffectRecord g_0x0063dec8[];   // the 256 records (EQ_Spell::OldParticleEffect points into them)
extern int g_0x007b9644; // CastingRelated_Particle
// 0x0052cbe7 CEverQuest::StartCasting
// Mac __ZN10CEverQuest12StartCastingEPv, PPC StartCasting__10CEverQuestFPv; the old label was CEverQuest_v::StartCasting (no
// class CEverQuest_v in our code).

extern "C" int g_0x00806154;   // numbuffer

#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
int __cdecl DoParticleEffect(int effectType, SpellEffectRecord* effectData, EQPlayer* sourceEntity, EQPlayer* targetEntity, struct EQEffect* effect, float* customPositionPtr, int actorPtr, unsigned long effectDuration);   // definer's C++ declaration; 0x0052bee2
extern "C" bool IsValidSpellIndex(int);                             // 0x004d79ea; IsValidSpellIndex
extern "C" int  orderedStringExpansion(char*, const char*, char**, int, int);  // 0x004f7ea2; orderedStringExpansion
#include "EQMisc.h"   // EqGetTime 0x004f35e0
int __cdecl IsRoguePoison(short spellId);   // definer's C++ declaration; 0x004c4753
int DoSpellEffect(int effectType, EQ_Spell* spell, EQPlayer* targetEntity, EQPlayer* casterEntity, int positionData, struct EQMissile* missile, unsigned long duration);   // definer's C++ declaration; 0x0052ca8d


#include "StringTable.h"

#include "CEverQuest.h"

#include "EQPMInfo.h"
#include "Packets.h"   // BeginCast_Struct, message 0x40A9
// castingPacket is message 0x40A9's BeginCast_Struct (from HandleWorldMessage, and from CastSpell for our own casts), read
// through the typed local bc. The parameter stays void*: a typed one needs a forward declaration in CEverQuest.h, which
// renumbers MainThread's and EventThread's $T labels that link_facts/scope_tables.txt pins (a reviewed edit, as ReportDeath's was).
void CEverQuest::StartCasting(void* castingPacket)   // 0x0052cbe7
{
    int castResult;
    int zero = 0;
    int caster;
    EQ_Spell* spellData;
    int groupSetting;
    char messageBuffer[256];
    char spellCastMessage[128];
    float fdist, fY, fX, zPos;
    CEverQuest* self = this;
    BeginCast_Struct* bc = (BeginCast_Struct*)castingPacket;

    unsigned short id = bc->caster_id;
    if (id <= 0 || id >= 5000)
        caster = 0;
    else
        caster = (int)g_EntityArray[id];
    if (caster == 0) {
        EQTRACE("caster is NULL (in Startcasting)!\n");   // 0x00402314; 0x00612634
        return;
    }

    if (bc->spell_id == -1) {
        unsigned int dist = (unsigned int)bc->cast_time;
        fdist = (float)dist;
        fY = (float)(t3dFloatFastCosine(((EQPlayer*)caster)->Heading) * fdist + ((EQPlayer*)caster)->Y);   // 0x007f9990
        fX = (float)(t3dFloatFastSine(((EQPlayer*)caster)->Heading) * fdist + ((EQPlayer*)caster)->X);   // 0x007f9994
        zPos = (float)(g_pDisplay->GetFloorHeight(fY, fX, ((EQPlayer*)caster)->Z) + 3.0f); // 0x004b395c; 0x005e8594
        EQTRACE("hook xyz = %f, %f, %f\n", (double)fY, (double)fX, (double)zPos);   // 0x00402314; 0x0061261c
        char env = g_pDisplay->GetEnvironment(fY, fX, zPos, 0); // 0x004b3eeb
        if (env == 0) return;
        if (env == 3) return;
        if (env == 7) return;
        float zTop = g_pDisplay->FindZoneTopZ(fY, fX, zPos); // 0x004b3e35
        if (zTop == (-1.0e+27f)) return;   // 0x005e76f4
        float pos[3];
        pos[0] = fY;
        pos[1] = fX;
        pos[2] = zTop;
        DoParticleEffect(2, &g_0x0063dec8[61], (EQPlayer*)caster, 0, 0, (float*)((int)pos), 0, 500);   // 0x0052bee2; record 61 = 0x00667810, the splash
        g_pDisplay->PlaySoundAtLocation(fY, fX, zTop, 99); // 0x004afb26
        return;
    }
    else {

    if (!IsValidSpellIndex(bc->spell_id)) goto trace_invalid;   // 0x004d79ea
    {
        int spellIndex = bc->spell_id;
        if (spellIndex < 0 || spellIndex >= 4000)
            spellData = g_pSpellManager->DefaultSpell;
        else
            spellData = g_pSpellManager->Spells[spellIndex];
    }
    if (spellData == 0) {
trace_invalid:
        EQTRACE("the_spell is NULL (Startcasting) for spell nbr %d\n", (int)bc->spell_id);   // 0x00402314; 0x006125e8
        return;
    }

    if (spellData->SpellUsesDragonBreathEffect() != 0) {
        ((EQPlayer*)caster)->ActorInfo->DelayedSpellEffectTime = g_pDisplay->GameTimeMs + 1000;
        ((EQPlayer*)caster)->ActorInfo->DelayedSpellEffectDuration = 0x4e2;
        ((EQPlayer*)caster)->ActorInfo->DelayedSpellEffectSpellId = bc->spell_id;
        (g_pDisplay->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)((EQPlayer*)caster, spellData->CastingAnim, 1, 0, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's int last argument kept)
        return;
    }

    {
    g_0x007b9644 = 1;
    castResult = g_pDisplay->CalcAnimLength((EQPlayer*)caster, spellData->CastingAnim);
    g_0x007b9644 = 0;
    castResult += bc->cast_time;

    if (((EQPlayer*)caster)->Class != CLASS_BARD) {
        if (caster == (int)g_pSelf)
            build_token_string_PARAM((char*)(spellCastMessage), (int)(STR_YOU_BEGIN_CASTING), spellData->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        else
            build_token_string_PARAM((char*)(spellCastMessage), (int)(STR_BEGIN_CAST_SPELL), (char*)self->trimName(((EQPlayer*)caster)->Name), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)); // 0x00537d39
    } else {
        if (caster == (int)g_pSelf) {
            strcpy(spellCastMessage, spellData->YouCast);  // 0x005c63c0
        } else if (*spellData->OtherCasts == 0) {
            spellCastMessage[0] = 0;
        } else {
            char* args[2];
            args[0] = (char*)self->trimName(((EQPlayer*)caster)->Name); // 0x00537d39
            args[1] = spellData->OtherCasts;
            orderedStringExpansion(spellCastMessage, g_pStringTable->getString(STR_CASTING_MESSAGE_FORMAT, 0), args, -1, 0); // 0x004f7ea2; 0x007f9490; 0x00550efe
        }
    }

    if (caster == (int)g_pSelf
        && (int)g_pSelf->ActorInfo->CastingTimeout == 0
        && g_pSelf->ActorInfo->CastingSpellId == -1) {
        if ((char)g_pSelf->IsGameMaster != 0) {
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_ITEM_CAST_TIME), (char*)(_itoa(bc->cast_time, (char*)(&g_0x00806154), 10)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));  // 0x005d65ab
            strcat(spellCastMessage, messageBuffer);  // 0x005c63d0
        }
        g_pSelf->ActorInfo->CastingSpellId = bc->spell_id;
        g_pSelf->ActorInfo->CastingTimeout = EqGetTime() + bc->cast_time;
        g_pSelf->ActorInfo->CastingSpellCastTime = bc->cast_time;
    }

    if ((char)g_pSelf->IsGameMaster != 0)
        sprintf(spellCastMessage, "%s (%s)", spellCastMessage, (int)spellData->Name);  // 0x005c5f6c; 0x006125e0

    if (((EQPlayer*)caster)->Class == CLASS_BARD) {
        if (caster == (int)g_pSelf) {
            if (g_filter_bardsongs == 3) goto do_effect;
            dsp_chat(spellCastMessage, 0x108, 1);
            goto do_effect;
        } else {
            int p = (int)g_GroupMembers;
            while (p < (int)g_GroupMembers + 0x14) {
                if (caster == *(int*)p) {
                    if (g_filter_bardsongs == 0 || g_filter_bardsongs == 2) goto show_120;
                    goto do_effect;
                }
                p += 4;
            }
            if (g_filter_bardsongs != 0) goto do_effect;
            goto show_120;
        }
    } else {
        if (caster == (int)g_pSelf) {
            if (IsRoguePoison(bc->spell_id) != 0) goto do_effect;   // 0x004c4753
            dsp_chat(spellCastMessage, 0x108, 1);
            goto do_effect;
        } else {
            int p = (int)g_GroupMembers;
            while (p < (int)g_GroupMembers + 0x14) {
                if (caster == *(int*)p) {
                    if (g_filter_pcspells == 0 || g_filter_pcspells == 2) goto show_120;
                    goto do_effect;
                }
                p += 4;
            }
            if (((EQPlayer*)caster)->Type != 0) {
                if (g_filter_npcspells != 0) goto do_effect;
            } else {
                if (g_filter_pcspells != 0) goto do_effect;
            }
            goto show_120;
        }
    }

show_120:
    dsp_chat(spellCastMessage, 0x120, 1);

do_effect:
    DoSpellEffect(0, spellData, (EQPlayer*)caster, (EQPlayer*)caster, 0, 0, castResult);   // 0x0052ca8d
    }
    }
}
