#include "SkillManager.h"

// 0x004b75d8 AltAdvManager_CalculateHideTimeReduce


#include "EQ_Character.h"

#include "AltAdvManager.h"
int AltAdvManager::CalculateHideTimeReduce(EQ_Character* character)   // 0x004b75d8
{
    int timer = SkillDict[0x1d]->ReuseTimer;
    int level = character->GetAbility(0xd1); // 0x004c3fb0
    if (level == 1) { timer -= 0x3e8; }
    else if (level == 2) { timer -= 0x7d0; }
    else if (level == 3) { timer -= 0xbb8; }
    return timer;
}
