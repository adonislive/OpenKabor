// 0x00471236 EQ_Main_CalcOffense
#include "EQ_Equipment.h"
#include "EQPlayer.h"
#include "EQ_Main.h"

#include "EQ_PC.h"

#include "EQ_Character.h"
int EQ_Main::CalcOffense()   // 0x00471236
{
    EQ_PC* charInfo = g_pCharInfo;
    EQ_Equipment* item = (EQ_Equipment*)(charInfo->Inventory[13]);
    unsigned short skillId;
    short toHitBonus;
    short offenseRating;
    if (item != 0) {
        if (item->Type == 0) {
            if (item->IsWeapon()) {   // IsWeapon 0x004cd9c2
                char used = g_pSelf->SkillUsed(item->Skill); // 0x0050ba7e
                charInfo = g_pCharInfo;
                skillId = (unsigned char)used;
                toHitBonus = (charInfo->*(short (EQ_Character::*)(unsigned short))&EQ_Character::compute_tohit)(skillId);   // 0x004b9b96 (definer takes int)
                offenseRating = g_pCharInfo->offense(skillId); // 0x004b9dda
                goto done;
            }
            toHitBonus = g_pCharInfo->compute_tohit(0x1c);   // 0x004b9b96
            offenseRating = g_pCharInfo->offense(0x1c); // 0x004b9dda
            goto done;
        }
    }
    toHitBonus = charInfo->compute_tohit(0x1c);   // 0x004b9b96
    offenseRating = g_pCharInfo->offense(0x1c); // 0x004b9dda
done:
    return ((int)offenseRating + (int)toHitBonus) * 1000 / 744;
}
