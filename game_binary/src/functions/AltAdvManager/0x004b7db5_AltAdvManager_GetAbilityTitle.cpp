#include "EQPlayer.h"   // the entity GetAbilityTitle gets is the EQPlayer (its ctor passes this); its ActorInfo holds the AA ranks at +0x338

// 0x004b7db5 AltAdvManager_GetAbilityTitle
// MMOBUGS's list, Mac and PPC name it as our code does; the label had the stand-in class AltAdvManager_v.

#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "EQPMInfo.h"
int AltAdvManager::GetAbilityTitle(EQPlayer* entity)   // 0x004b7db5
{
    int generalPts = 0;
    int archPts = 0;
    int classPts = 0;
    unsigned char rank = 0;

    if (entity == 0 || entity->ActorInfo == 0) {
        return 0;
    }

    for (int i = 0; i < 0xe3; i++) {
        char t = (char)Abilities[i]->Type;
        if (t == 1) {
            generalPts += TotalPointsInSkill(entity->ActorInfo->AltAdvAbilities[i], i); // 0x004b78a9
        } else if (t == 2) {
            archPts += TotalPointsInSkill(entity->ActorInfo->AltAdvAbilities[i], i); // 0x004b78a9
        } else if (t == 3) {
            classPts += TotalPointsInSkill(entity->ActorInfo->AltAdvAbilities[i], i); // 0x004b78a9
        }
    }

    if (generalPts >= 6) rank = 1;
    if (archPts >= 12) rank = 2;
    if (classPts >= 24) rank = 3;

    return rank;
}
