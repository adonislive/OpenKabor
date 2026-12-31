// 0x004ba3cf -- VarB: roll written BEFORE dispatch (gotos), so switch default is the LAST pred
#include "EQMisc.h"

#include "EQ_Character.h"
#include "EQ_Equipment.h"

short EQ_Character::ElementResistDmg(EQ_Equipment* equipment, int characterPtr)
{
    unsigned short damageAmount = 0;
    if (equipment != 0
        && equipment->ElemDmgAmount > 0
        && equipment->ElemDmgType != 0) {
        damageAmount = equipment->ElemDmgAmount;
    }

    unsigned int resistanceValue = equipment->ElemDmgType;
    int resist;
    goto dispatch;

roll:
    if ((short)resist > 0xc8) return 0;
    {
        int randomValue = RandNbr();
        short resistanceCheck = (short)(randomValue % 0xc9 - resist);
        if (resistanceCheck < 1) return 0;
        if (resistanceCheck > 0x63) return damageAmount;
        return (short)((int)resistanceCheck * (int)(short)damageAmount / 100);
    }

dispatch:
    switch (resistanceValue) {
    case 1: resist = this->save_magic(characterPtr); goto roll;
    case 2: resist = this->save_fire(characterPtr); goto roll;
    case 3: resist = this->save_cold(characterPtr); goto roll;
    case 4: resist = this->save_poison(characterPtr); goto roll;
    case 5: resist = this->save_disease(characterPtr); goto roll;
    default: return 0;
    }
}
