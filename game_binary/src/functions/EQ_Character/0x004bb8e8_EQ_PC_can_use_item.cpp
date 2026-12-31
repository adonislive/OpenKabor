#include "EQ_Equipment.h"
#include "EQ_Item.h"
// 0x004bb8e8 EQ_PC_can_use_item  (thiscall, 1 stack param, RET 4)
// Our code's name (the callgraph's can_use_item). Mac, PPC and MMOBUGS's list have it as EQ_Character::CanUseItem; ours stays an
// EQ_PC member: it reads Deity, an EQ_PC field in our layout (EQ_PC.h:49), and as EQ_Character::CanUseItem this file did not
// compile.
// Nested: outer if(Type==0){ if(this!=0&&class==20000) c=1; else {body; c=req==3} } else c=1.
// Two c=1 arms -> inline join positioned AFTER the class check (0x910); body after it.

#include "EQ_PC.h"

int EQ_PC::can_use_item(EQ_Item* itemPtr)   // 0x004bb8e8 (this = the character)
{
    short requirementsMet = 0;
    int playerRace = (unsigned short)Race;
    int canUseItem;

    if (itemPtr->Type != requirementsMet) {
        canUseItem = 1;
    } else if (this == 0 || Deity != DEITY_MNPC) {
        if (((EQ_Equipment*)itemPtr)->Classes & (1 << ((char)Class - 1)))
            requirementsMet = 1;
        unsigned int deity = ((EQ_Equipment*)itemPtr)->Deity;
        if (deity == 0) {
            requirementsMet++;
        } else {
            short charDeity = Deity;
            if (charDeity != DEITY_AGNOSTIC && (deity & (1 << (charDeity - 0xc8))) != 0)
                requirementsMet++;
        }
        if (playerRace == RACE_IKSAR) {
            playerRace = RACE_AVIAK;
        } else if (playerRace == RACE_VAH_SHIR) {
            playerRace = RACE_WERE_WOLF;
        }
        if ((((EQ_Equipment*)itemPtr)->Races & (1 << (playerRace - 1))) != 0 ||
            ((EQ_Equipment*)itemPtr)->Skill == 0x14) {
            requirementsMet++;
        }
        unsigned char itemLevelRequirement = ((EQ_Equipment*)itemPtr)->CastingLevelEx;
        if (itemLevelRequirement > 0x32 && itemLevelRequirement < 0x80 &&
            itemLevelRequirement > Level) {
            requirementsMet = 0;
        }
        if (((EQ_Equipment*)itemPtr)->RequiredLevel > (short)Level) {
            requirementsMet = 0;
        }
        canUseItem = (requirementsMet == 3);
    } else {
        canUseItem = 1;
    }
    return canUseItem;
}
