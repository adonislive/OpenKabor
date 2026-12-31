#include "EQ_Spell.h"
#include "SpellManager.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
// 0x004c5a5d EQ_Character_CastingRequirementsMet

class EQ_Character;   // class, as EQ_Character.h (plan rule 4); struct here made its references spell PAU

extern "C" {
    bool  IsValidSpellIndex(int);                      // 0x004d79ea; IsValidSpellIndex (cdecl)
    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (cdecl) -- own pick-any copy


}
int __cdecl IsRoguePoison(short spellId);   // definer's C++ declaration; 0x004c4753
#include "EQMisc.h"


#include "EQ_Character.h"

#include "CEverQuest.h"

struct SpellTextPacket {
    short spawnId;
    char  buffer[514];
};

#include "StringTable.h"

#include "EQPlayer.h"
#include "EQPMInfo.h"
extern "C" char string_TheSpellIsNULLInCastingRequirementsMet[];   // 0x00607088
// 0x004c5a5d
char EQ_Character::CastingRequirementsMet(short spell_ID)
{
    float deltaY;
    float deltaX;
    short missingReagentCount;
    int   loopCounter;

    int   randomRoll;
    int   rollCount;
    EQ_Spell* currentSpell;
    short skillValue;   // IHaveSkill 0x004bfff5 returns short
    int   i;
    short j;
    char  focusUsed;
    unsigned short missingReagentIDs[104];
    char  interruptMessage[256];
    SpellTextPacket pkt;
    char  requirementsMet;

    int   zero = 0;
    int   sid = spell_ID;
    int   spDword;

    if (!IsValidSpellIndex(sid))   // 0x004d79ea
        goto L_trace;

    if (sid < 0 || sid >= 0xfa0)
        currentSpell = g_pSpellManager->DefaultSpell;
    else
        currentSpell = g_pSpellManager->Spells[sid];
    if (currentSpell == 0)
        goto L_trace;

    if (currentSpell->Uninterruptible != 0)
        goto L_ret1;
    spDword = *(int*)&spell_ID;
    if (IsRoguePoison((short)spDword) != 0)   // 0x004c4753
        goto L_ret1;

    {
        EQPlayer* charInfo;
        charInfo = SpawnInfo;
        if (charInfo->MovementSpeed == 0.0f && ((short)spDword == 0x57 || (short)spDword == 0x58 || (short)spDword == 0xad6))   // 0x005e6f4c
            goto L_ret1;
        if ((char)(charInfo)->Type != 0)
            goto L_ret1;

        missingReagentCount = (short)zero;
        requirementsMet = (char)zero;

        if (Class == CLASS_BARD) {
            if (CalculateBardSongMod((short)spDword) != 0)
                goto L_ret1;
            return 0;
        }
        if (StandingState != 0x64) {
            token_string_to_client(this, (int)(STR_YOU_MUST_STAND_UPRIGHT_AND_STILL), (int)(0x121), (short)(zero));
            return 0;
        }

        {
            float deltaY;
            float deltaX;
            EQPMInfo* actor = charInfo->ActorInfo;
            deltaX = charInfo->Y - actor->CastStartY;
            deltaY = charInfo->X - actor->CastStartX;
            if ((int)(actor)->AttachedEntity != zero) {
                deltaX = charInfo->MovementSpeedY;
                deltaY = charInfo->MovementSpeedX;
            }
            if ((int)(actor)->AttachedEntity != zero)
                goto L_castcount;
            {
                float adx = deltaX < 0.0f ? -deltaX : deltaX;   // 0x005e6f4c
                if (adx <= 0.1) {
                    float ady = deltaY < 0.0f ? -deltaY : deltaY;   // 0x005e6f4c
                    if (ady <= 0.1)
                        goto L_castcount;
                }
                goto L_f5c;
            }
L_castcount:
            if (Unknown0CFC == zero)
                goto L_reagents;
L_f5c:
            if (charInfo->MovementSpeed != 0.0f)   // 0x005e6f4c
                goto L_x87;
            {
                float adx = deltaX < 0.0f ? -deltaX : deltaX;   // 0x005e6f4c
                if (adx > 1.0)
                    goto L_x87;
                float ady = deltaY < 0.0f ? -deltaY : deltaY;   // 0x005e6f4c
                if (ady > 1.0)
                    goto L_x87;
            }
            {
                int v = (Unknown0CFC * 3) / 4;
                loopCounter = v + 1;
                if (loopCounter < 1)
                    loopCounter = 1;
                skillValue = IHaveSkill(SKILL_CHANNELING);   // 0x004bfff5
                if (skillValue == 0)
                    goto L_x87;
                {
                    int factor = 100;
                    randomRoll = RandNbr() % 0x186 + 1;
                    EQPlayer* ci = SpawnInfo;
                    if (ci != 0 && (int)(ci)->ActorInfo != 0) {
                        int ab = GetAbility(0x18);
                        if (ab == 1) factor = 0x5f;
                        else if (ab == 2) factor = 0x5a;
                        else if (ab == 3) factor = 0x55;
                        randomRoll = (randomRoll * factor) / 100;
                    }
                }
                i = 0;
                if (loopCounter > 0) {
                    int classIdx = Class;

                    do {
                        int bonus = 0;
                        if (Level > currentSpell->ClassLevel[classIdx] + 5)
                            bonus = ((Level - currentSpell->ClassLevel[classIdx]) * 6) / 2 + 0x23;
                        int chance = bonus + (skillValue + Level);
                        if (chance > 0x172)
                            chance = 0x172;
                        if (randomRoll > chance && randomRoll >= 0x27)
                            goto L_x87;
                        i++;
                    } while (i < loopCounter);
                }
                token_string_to_client(this, (int)(STR_REGAIN_AND_CONTINUE), (int)(0x108), (short)(0));
                if (zero) goto L_x87;
            }
        }
        goto L_reagents;
L_x87:
        return 0;

L_reagents:
        j = 0;
        do {
            if (currentSpell->SpellAffectIndex(0x21)) break; // 0x004d79c8
            if (currentSpell->SpellAffectIndex(0x47)) break; // 0x004d79c8
            if (currentSpell->SpellAffectIndex(0x6a)) break; // 0x004d79c8
            if (currentSpell->SpellAffectIndex(0x6c)) break; // 0x004d79c8
            {
                unsigned short comp = (unsigned short)currentSpell->NoExpendReagent[j];
                if (comp != 0xffff) {
                    if (FindItemByRecord(comp, 0, 0) == 0) {   // 0x004c34e4
                        requirementsMet = 1;
                        missingReagentIDs[missingReagentCount] = currentSpell->NoExpendReagent[j];
                        missingReagentCount++;
                    }
                }
            }
            j++;
        } while (j < 4);
        goto L_aftercomps;

L_aftercomps:
        {
            loopCounter = 0;
            do {
                unsigned short rid = currentSpell->ReagentId[loopCounter];
                if (rid != 0xffff) {
                    if (!FindItemQty(rid, currentSpell->ReagentCount[loopCounter])) {   // 0x004c358d
                        requirementsMet = 1;
                        missingReagentIDs[missingReagentCount] = currentSpell->ReagentId[loopCounter];
                        missingReagentCount++;
                    }
                }
                loopCounter++;
            } while (loopCounter != 4);

            if (!requirementsMet) {
                if (Class == CLASS_MAGICIAN
                    && GetAbility(0x43) != 0
                    && currentSpell->SpellAffectIndex(0x21) != 0) // 0x004d79c8
                    goto L_ret1;

                focusUsed = 0;
                int k = 0;
                do {
                    if (currentSpell->ReagentId[k] != -1) {
                        rollCount = 0;
                        while ((short)rollCount < currentSpell->ReagentCount[k]) {
                            EQPlayer* ci = SpawnInfo;
                            EQ_Equipment* focusOut;                            focusOut = 0;
                            int focus;
                            int rid2 = currentSpell->ReagentId[k];
                            if (ci != 0
                                && (int)(ci)->ActorInfo != 0
                                && (int)(ci)->ActorInfo->CastingSpellCastTime == 0
                                && rid2 != 0x26eb
                                && rid2 != 0x276c
                                && rid2 != 0x276e) {
                                char ok = 0;
                                focus = GetFocusConserveRegChance(currentSpell, &focusOut);   // 0x004c3fe3
                                if (focus != 0)
                                    ok = (char)(RandNbr() % 100 + 1 <= focus);
                                if (ok && focusUsed == 0 && focusOut != 0) {
                                    focusUsed = 1;
                                    goto L_continue;
                                }
                            }
                            if (ExpendItemCharge(-1, currentSpell->ReagentId[k]) == 0) {
                                requirementsMet = 1;
                                missingReagentIDs[missingReagentCount] = currentSpell->ReagentId[k];
                                missingReagentCount++;
                                break;
                            }
L_continue:
                            rollCount++;
                        }
                    }
                    k++;
                } while (k != 4);

            }
        }

        if (requirementsMet) {
        sprintf(interruptMessage,  // 0x005c5f6c
                     g_pStringTable->getString(STR_INTERRUPT_SPELL_OTHER, 0), // 0x007f9490; 0x00550efe
                     g_pEverQuest->stripName(Name)); // 0x00537e4b
        if (Class != CLASS_BARD) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOUR_CASTING_HAS_BEEN_INTERRUPTED, 0), 0x121, 1); // 0x007f9490; 0x00550efe
        } else if (g_filter_bardsongs != 3) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOUR_CASTING_HAS_BEEN_INTERRUPTED, 0), 0x121, 1); // 0x007f9490; 0x00550efe
        }
        strcpy(pkt.buffer, interruptMessage);  // 0x005c63c0
        return 0;
        }
        goto L_ret1;
    }

L_trace:
    EQTRACE((int)string_TheSpellIsNULLInCastingRequirementsMet);   // 0x00402314; 0x00607088
    goto L_x87;
L_ret1:
    return 1;
}
