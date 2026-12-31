#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Item.h"
// 0x004ba538 EQ_Character_GetFoodDrinkBonus
// Mac (__ZN12EQ_Character17GetFoodDrinkBonusEss) and PPC (GetFoodDrinkBonus__12EQ_CharacterFss) name it, the same signature;
// ours was GetAttributeModifierFromItems (MMOBUGS's list has CalcFoodDrinkBonus(int) here, EQClasses.cpp:3925). It walks the
// main inventory slots 22-29, where food and drink are kept; every stat and save function calls it. (415B target)

#include "EQ_Character.h"
#include "EQPlayer.h"

short EQ_Character::GetFoodDrinkBonus(unsigned short itemType, short attributeType)
{
    int result = (int)SpawnInfo;
    if (result == 0 || ((EQPlayer*)result)->Type != 1) {
        int slotIndex = 0x16;
        EQ_Item** currentItem = &Inventory[22];
        for (; slotIndex <= 0x1d; slotIndex++, currentItem++) {
            result = (int)*currentItem;
            if (result != 0) {
                if (((EQ_Item*)result)->Type == 0) {
                    if (((EQ_Equipment*)result)->Skill == itemType) {
                        switch (attributeType) {
                        case 0: goto L0;
                        case 1: goto L1;
                        case 2: goto L2;
                        case 3: goto L3;
                        case 4: goto L4;
                        case 5: goto L5;
                        case 6: goto L6;
                        case 7: goto L7;
                        case 8: goto L8;
                        case 9: goto L9;
                        case 10: goto L10;
                        case 11: goto L11;
                        }
                    }
                }
                else {
                    result = (int)*currentItem;
                    if (result != 0 && ((EQ_Item*)result)->Type == 1) {
                        int count = ((EQ_Container*)result)->Capacity;
                        int itemIndex = 0;
                        if (count > 0) {
                            EQ_Item** containerItemPtr = &((EQ_Container*)result)->items[0];
                            do {
                                result = (int)*containerItemPtr;
                                if (result != 0 && ((EQ_Item*)result)->Type == 0 && ((EQ_Equipment*)result)->Skill == itemType) {
                                    switch (attributeType) {
                                    case 0: goto L0;
                                    case 1: goto L1;
                                    case 2: goto L2;
                                    case 3: goto L3;
                                    case 4: goto L4;
                                    case 5: goto L5;
                                    case 6: goto L6;
                                    case 7: goto L7;
                                    case 8: goto L8;
                                    case 9: goto L9;
                                    case 10: goto L10;
                                    case 11: goto L11;
                                    }
                                }
                                itemIndex++;
                                containerItemPtr++;
                            } while (itemIndex < count);
                        }
                    }
                }
            }
        }
        return 0;
    }
    return 0;
L0: return (short)(char)((EQ_Equipment*)result)->Strength;
L1: return (short)(char)((EQ_Equipment*)result)->Stamina;
L2: return (short)(char)((EQ_Equipment*)result)->Agility;
L3: return (short)(char)((EQ_Equipment*)result)->Dexterity;
L4: return (short)(char)((EQ_Equipment*)result)->Wisdom;
L5: return (short)(char)((EQ_Equipment*)result)->Intelligence;
L6: return (short)(char)((EQ_Equipment*)result)->Charisma;
L7: return (short)(char)((EQ_Equipment*)result)->SaveMagic;
L8: return (short)(char)((EQ_Equipment*)result)->SaveCold;
L9: return (short)(char)((EQ_Equipment*)result)->SaveFire;
L10: return (short)(char)((EQ_Equipment*)result)->SavePoison;
L11: return (short)(char)((EQ_Equipment*)result)->SaveDisease;
}
