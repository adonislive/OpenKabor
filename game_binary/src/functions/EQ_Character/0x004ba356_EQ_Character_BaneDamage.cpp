// 0x004ba356 -- priority = ref count; the 5/5 tie hands ESI to the
// first-compared var; every copy/CSE/decl/type/volatility trick to shed an R ref is erased
// before the weight pass.
// Assumption under test: "an extra targetFaction reference must cost bytes". c2 demonstrably
// CROSS-JUMPS here (+0x45 `jmp 0x4ba3bf` merges the race-only arm into the faction arm's
// shared `jne done; movzx ax,dl` tail) -- and cross-jumping compares REGISTER-ALLOCATED code,
// so it runs AFTER the weight pass. Duplicate the faction-match tail into the `targetRace==0`
// edge: F gets a 6th IL ref at weight time (-> F=ESI, the original's web) and the duplicate
// tail is cross-jumped back away, costing nothing.

#include "EQ_Character.h"
#include "EQ_Equipment.h"
// 0x004ba356 EQ_Character_BaneDamage
// MMOBUGS's list and PPC (BaneDamage__12EQ_CharacterFP12EQ_Equipment) name it, the same signature; ours was CheckRaceFactionBonus.
// It reads the weapon's BaneDmgRace against the target: bane damage. Caller: GetSkillBaseDamage 0x004bdc9c.

short EQ_Character::BaneDamage(EQ_Equipment* equipment)
{
    unsigned short result = 0;
    unsigned char bonusValue;
    int targetRace;
    int targetFaction;
    if ((int)equipment == result || (int)SpawnInfo == result)
        return result;
    targetRace = equipment->BaneDmgRace;
    targetFaction = equipment->BaneDmgBody;
    if (targetRace == result && targetFaction == result)
        goto done;
    bonusValue = equipment->BaneDmgAmount;
    if (bonusValue <= (unsigned char)result)
        goto done;
    if (targetRace != result) {
        if (targetFaction == result) {
            if (targetRace == (unsigned short)Race)   // (unsigned short) on purpose (measured): plain Race (short) changes the code -- the race id is zero-extended
                result = bonusValue;
            goto done;
        }
    }
    else {
        if (targetFaction == result)
            goto done;
    }
    if (targetRace == result) {
        if (targetFaction == Unknown008E)
            result = bonusValue;
        goto done;
    }
    if (targetFaction == result)
        goto done;
    if (targetRace != (unsigned short)Race)   // (unsigned short) on purpose (measured): plain Race (short) changes the code -- the race id is zero-extended
        goto done;
    if (targetFaction == Unknown008E)
        result = bonusValue;
done:
    return result;
}
