#include "EQ_Equipment.h"
#include "EQ_PC.h"
// 0x004f313b DisplayPCBonus2HDam
int DisplayPCBonus2HDam(EQ_Character* character, EQ_Equipment* item)   // 0x004f313b; (EQ_Character*, EQ_Equipment*) as Mac and PPC give it
{
    if (character == 0)
        return 0;
    unsigned char level = character->Level;
    unsigned char level2 = character->Level;
    if (level < 0x1c)
        return 0;

    int result;
    unsigned char classType = character->Class;
    switch (classType) {
    case CLASS_WARRIOR: case CLASS_PALADIN: case CLASS_RANGER: case CLASS_SHADOWKNIGHT: case CLASS_MONK: case CLASS_BARD: case CLASS_ROGUE: case CLASS_BEASTLORD:
        result = (level - 0x1c) / 3 + 1;
        {
            unsigned char itemType = item->Skill;
            if (itemType == 1 || itemType == 4 || itemType == 0x23) {
                unsigned char f9 = item->AttackDelay;
                if (f9 >= 0x1c) {
                    if (level > 0x1d) {
                        int bonus = (level - 0x1e) / 5 + 1;
                        if (level > 0x32) {
                            bonus++;
                        }
                        if (level2 > 0x32) {
                            int c = level - 0x32;
                            if (level > 0x36) c++;
                            if (level > 0x38) c++;
                            if (level > 0x3a) c++;
                            if (level > 0x3b) c++;
                            bonus += (f9 * c) / 40;
                        }
                        result += bonus;
                    }
                } else {
                    result++;
                }
                if (f9 >= 0x28) {
                    int v = (f9 - 0x28) / 3 + 1;
                    if (f9 >= 0x2b) v++;
                    if (f9 >= 0x2d) v++;
                    result += v;
                }
            }
        }
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
