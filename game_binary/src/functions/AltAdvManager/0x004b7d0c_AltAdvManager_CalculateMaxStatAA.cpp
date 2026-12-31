
// 0x004b7d0c AltAdvManager_CalculateMaxStatAA
// v11: split min-branch into separate branches to prevent tail merge

#include "EQ_PC.h"   // the real class

#include "AltAdvEntry.h"
#include "AltAdvManager.h"
int AltAdvManager::CalculateMaxStatAA(EQ_Character* character, int statType)   // 0x004b7d0c
{
    int totalBonus = 0;
    int ability = 0x8e;
    EQ_Character* pc = character;
    if (pc->GetAbility(ability)) {
        int v = pc->GetAbility(ability);
        int cap = Abilities[0x8e]->RanksPerLevel
                * (character->Level - 0x3c);
        totalBonus = cap * 5;
        if (v <= cap)
            totalBonus = v * 5;
    }
    ability = 0x90;
    if (pc->GetAbility(ability)) {
        if (statType == 5) {
            if (!pc->IsMage())
                goto done;
        } else if (statType != 4) {
            goto done;
        }
        int v = pc->GetAbility(ability);
        int cap = Abilities[0x90]->RanksPerLevel
                * (character->Level - 0x3c);
        // split into two separate branches to prevent tail merge
        if (v > cap) {
            totalBonus += cap * 10;
        } else {
            totalBonus += v * 10;
        }
    }
done:
    return totalBonus;
}
