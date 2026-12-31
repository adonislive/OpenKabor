
// 0x004b9c7d EQ_Character_defense_agility_bonus

#include "EQ_Character.h"
// 0x004b9c7d

short EQ_Character::defense_agility_bonus()
{
    int agilityCheck = (int)(short)Agi();
    int finalResult;

    if (agilityCheck < 0x28) {
        finalResult = ((agilityCheck - 0x28) * 0x19) / 0x28;
    }
    else if (agilityCheck > 0x4a) {
        int diff;
        diff = 200;
        diff -= agilityCheck;
        if ((short)diff < 0) diff = 0;
        unsigned char lvl = Level;
        short baseValue;
        short x;
        if (lvl < 7) {
            x = (short)diff / 5;
            baseValue = 0x23;
        }
        else if (lvl < 0x14) {
            x = (short)diff / 5;
            baseValue = 0x37;
        }
        else if (lvl < 0x28) {
            x = (short)diff / 5;
            baseValue = 0x46;
        }
        else {
            x = (short)diff / 5;
            baseValue = 0x50;
        }
        finalResult = ((short)(baseValue - x) << 1) / 3;
    }
    else {
        if (agilityCheck > 0x3c) {
            short x = (short)(200 - agilityCheck) / 5;
            short baseValue = 0x1c;
            finalResult = ((short)(baseValue - x) << 1) / 3;
        }
        else {
            return 0;
        }
    }

    return (short)finalResult;
}
