#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "EQ_Character.h"
// 0x004c3bfa EQ_Character_CheckFoodAndWater
// MMOBUGS's list (EQClasses.cpp:4174) and PPC (CheckFoodAndWater__12EQ_CharacterFv) name it; ours was CalculateHungerThirstStatus.
// It counts the food and drink in inventory slots 22-29. Caller: ProcessHungerandThirst 0x004c0f62.

int EQ_Character::CheckFoodAndWater()
{
    short drinkCount = 0;
    short foodCount = 0;
    int statusCode = 0;

    EQ_Item** slotPtr = &Inventory[22];
    int remaining = 8;
    do {
        EQ_Item* item = (EQ_Item*)*slotPtr;
        if (item != 0) {
            if (item->Type == 0) {
                if (((EQ_Equipment*)item)->Skill == 0xe) {
                    foodCount = foodCount + (unsigned short)((EQ_Equipment*)item)->StackCount;
                }
                if (((EQ_Equipment*)item)->Skill == 0xf) {
                    drinkCount = drinkCount + (unsigned short)((EQ_Equipment*)item)->StackCount;
                }
            } else if (item->Type == 1) {
                short numContained = (short)(unsigned short)((EQ_Container*)item)->Capacity;
                if (numContained > 0) {
                    EQ_Item** contPtr = ((EQ_Container*)item)->items;
                    int cnt = numContained;
                    do {
                        EQ_Equipment* subItem = (EQ_Equipment*)*contPtr;
                        if (subItem != 0 && subItem->Type == 0) {
                            if (subItem->Skill == 0xe) {
                                foodCount = foodCount + (unsigned short)subItem->StackCount;
                            }
                            if (subItem->Skill == 0xf) {
                                drinkCount = drinkCount + (unsigned short)subItem->StackCount;
                            }
                        }
                        contPtr++;
                        cnt--;
                    } while (cnt != 0);
                }
            }
        }
        slotPtr++;
        remaining--;
    } while (remaining != 0);

    if (foodCount == 0) {
        statusCode = 1;
    } else if (foodCount < 2) {
        statusCode = 2;
    }
    if (drinkCount == 0) {
        statusCode = statusCode + 4;
    } else if (drinkCount < 2) {
        statusCode = statusCode + 8;
    }
    return statusCode;
}
