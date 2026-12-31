class EQPlayer;
#include "EQ_PC.h"
// 0x0043655a CalcATKValue
// Mac (__Z12CalcATKValuev) and PPC (CalcATKValue__Fv) name it as our code does. One of the Suite_EQ module's free functions.
#include "EQ_Equipment.h"
#include "EQPlayer.h"

extern "C" int __cdecl CalcATKValue() {   // 0x0043655a
    short toHitBonus;
    short offenseRating;
    if (g_pSelf != 0) {
        EQ_PC* character = g_pCharInfo;
        EQ_Equipment* item = (EQ_Equipment*)(character->Inventory[13]);
        if (item != 0) {
            if (item->Type == 0) {
                if (item->IsWeapon()) {   // IsWeapon 0x004cd9c2
                    char used = g_pSelf->SkillUsed(item->Skill); // 0x0050ba7e
                    character = g_pCharInfo;
                    unsigned short skillId = (unsigned char)used;
                    toHitBonus = (character->*(short (EQ_Character::*)(unsigned short))&EQ_Character::compute_tohit)(skillId);   // 0x004b9b96 (definer takes int)
                    offenseRating = g_pCharInfo->offense(skillId); // 0x004b9dda
                    goto done;
                }
                toHitBonus = g_pCharInfo->compute_tohit(0x1c);   // 0x004b9b96
                offenseRating = g_pCharInfo->offense(0x1c); // 0x004b9dda
                goto done;
            }
        }
    }
    toHitBonus = g_pCharInfo->compute_tohit(0x1c);   // 0x004b9b96
    offenseRating = g_pCharInfo->offense(0x1c); // 0x004b9dda
done:
    return ((int)offenseRating + (int)toHitBonus) * 1000 / 744;
}
