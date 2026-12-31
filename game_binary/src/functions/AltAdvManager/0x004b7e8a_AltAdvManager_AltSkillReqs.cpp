// 0x004b7e8a AltAdvManager_AltSkillReqs
// MMOBUGS's list, Mac (__ZN13AltAdvManager12AltSkillReqsEP5EQ_PCi) and PPC name it, the same signature; ours was
// CheckAbilityRequirements. It checks an alternate-advancement ability's requirements for the character. Caller:
// CanTrainAbility 0x004b812a.
// member function, ECX=this, RET 8 cleans 2 stack args, /Os, EBP frame
//
// REGISTER MODEL (disasm_compare, session 5) -- 3 callee-saved regs, 4 candidates:
//   the original  ESI = abilityId | EDI = character THEN abilityEntry THEN i (SHARED,
//         disjoint ranges) | EBX = this, later reused as the cat-loop walker.
//   The sharing is what makes 4 values fit in 3 registers. Hoisting abilityEntry
//   above the 0x77 calls gives it a cross-call range so it can NO LONGER share
//   EDI with character -> abilityId falls out to EAX (+5B, measured).
//
// Weight rule: pref order is
//   ESI > EDI > EBX; higher Phase-1 weight takes the higher slot. `this` must be
//   the LOWEST of the three, so shed this-uses rather than adding competitors.
//   Dropping the `p = entries` copy removes a this-use -> registers correct.

#include "EQ_Character.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
int AltAdvManager::AltSkillReqs(EQ_PC* character, int abilityId)   // 0x004b7e8a
{
    int totalPoints = 0;

    if (!character) return 0;
    EQPlayer* charInfo = character->SpawnInfo;
    if (!charInfo) return 0;
    if (!(int)charInfo->ActorInfo) return 0;

    if (abilityId == 0x77) {
        if (((EQ_Character*)character)->GetAbility(0xe0) != 3) return 0; // 0x004c3fb0
        if (((EQ_Character*)character)->GetAbility(0x1d) != 3) return 0; // 0x004c3fb0
    } else if (Abilities[abilityId]->RequiredAbility == 0) {
        goto ret1;
    }

    {
    AltAdvEntry** abilityEntry = &Abilities[abilityId];
    short required = Abilities[abilityId]->RequiredAbility;

    if (required == -1) {
        for (int i = 0; i < 0xe3; i++) {
            int r = ((EQ_Character*)character)->GetAbility(i); // 0x004c3fb0
            if (r != 0 && Abilities[i]->Type == 1) {
                int pts;
                if (i == 0x8d) {
                    pts = TotalPointsInSkill(((EQ_Character*)character)->GetAbility(0x8d), 0x8d); // 0x004c3fb0 ; 0x004b78a9
                } else {
                    pts = ((EQ_Character*)character)->GetAbility(i); // 0x004c3fb0
                }
                totalPoints += pts;
            }
        }
        return (totalPoints >= 6) ? 1 : 0;
    }

    if (required == -2) {
        totalPoints = 0;
        for (int i = 0; i < 0xe3; i++) {
            int r = ((EQ_Character*)character)->GetAbility(i); // 0x004c3fb0
            if (r != 0 && Abilities[i]->Type == 2) {
                totalPoints += TotalPointsInSkill(((EQ_Character*)character)->GetAbility(i), i); // 0x004c3fb0 ; 0x004b78a9
            }
        }
        return (totalPoints >= 0xc) ? 1 : 0;
    }

    unsigned char cat = Abilities[abilityId]->Type;
    totalPoints = 0;
    int reqType;
    int i = 0;

    if (cat >= 4) {
        reqType = (int)required;
        // TRIGGER H: duplicated tail buys character a FREE weight reference --
        // c2 cross-jumps identical register-allocated blocks AFTER Phase-1
        // weighting, so this merges back out for zero bytes.
        if (((EQ_Character*)character)->GetAbility(reqType) < (*abilityEntry)->RequiredRank) goto ret0; // 0x004c3fb0
        goto ret1;
    } else {
        if (cat == 2) {
            for (; i < 0xe3; i++) {
                int r = ((EQ_Character*)character)->GetAbility(i); // 0x004c3fb0
                if (r != 0 && Abilities[i]->Type == 1) {
                    totalPoints += ((EQ_Character*)character)->GetAbility(i); // 0x004c3fb0
                }
            }
            if (totalPoints < 6) goto ret0;
        } else if (cat == 3) {
            for (; i < 0xe3; i++) {
                int r = ((EQ_Character*)character)->GetAbility(i); // 0x004c3fb0
                if (r != 0 && Abilities[i]->Type == 2) {
                    totalPoints += TotalPointsInSkill(((EQ_Character*)character)->GetAbility(i), i); // 0x004c3fb0 ; 0x004b78a9
                }
            }
            if (totalPoints < 0xc) goto ret0;
        } else {
            goto ret0;
        }
        reqType = (*abilityEntry)->RequiredAbility;
    }

    int rank = ((EQ_Character*)character)->GetAbility(reqType); // 0x004c3fb0
    if (rank < (*abilityEntry)->RequiredRank) goto ret0;
    goto ret1;
    }
ret0:
    return 0;
ret1:
    return 1;
}
