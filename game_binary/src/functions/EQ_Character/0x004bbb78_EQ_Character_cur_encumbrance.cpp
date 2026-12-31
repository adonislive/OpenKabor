#include "EQ_Item.h"
#include "EQ_Container.h"
// 0x004bbb78 EQ_Character_cur_encumbrance
extern const float g_0x005e5ba0;   // 0.1f at 0x005e5ba0 (data placement: eqgame reads this one; the literal is 0x005e6204)


#include "EQ_Character.h"

int EQ_Character::cur_encumbrance()
{
    float encumbrance = 0.0f;
    EQ_Item** skillPtr = Inventory;
    int loopCounter = 0x1e;
    do {
        EQ_Container* item = (EQ_Container*)*skillPtr;
        if (item != 0) {
            encumbrance += (float)item->Weight * g_0x005e5ba0;
            if (item->Type == 1) {
                int count = item->Capacity;
                if (count > 0) {
                    EQ_Item** inner = &item->items[0];
                    for (; count > 0; count--) {
                        int sub = (int)*inner;
                        if (sub != 0) {
                            float bonus = (100.0f - (float)item->WeightReduction) * 0.01f;
                            encumbrance += bonus * ((float)((EQ_Item*)sub)->Weight * g_0x005e5ba0);
                        }
                        inner++;
                    }
                }
            }
        }
        skillPtr++;
        loopCounter--;
    } while (loopCounter != 0);

    int maxWeightBonus = 0;
    EQ_Item** equipmentPtr = &Inventory[22];
    loopCounter = 8;

    int sumWeights = CursorCopper + CursorSilver
                   + CursorGold + CursorPlatinum
                   + Copper + Silver
                   + Gold + Platinum;
    float weight2 = (float)sumWeights * 0.025f;

    do {
        int eq;
        short t;
        if ((eq = (int)*equipmentPtr) != 0 && (t = ((EQ_Item*)eq)->ID) >= 0x4331 && t <= 0x433a) {
            int wb = (t - 0x4330) * 10;
            if (maxWeightBonus < wb) maxWeightBonus = wb;
        }
        if ((eq = (int)*equipmentPtr) != 0 && (t = ((EQ_Item*)eq)->ID) >= 0x433b && t <= 0x4344) {
            int wb = (t - 0x433a) * 10;
            if (maxWeightBonus < wb) maxWeightBonus = wb;
        }
        if ((eq = (int)*equipmentPtr) != 0 && (t = ((EQ_Item*)eq)->ID) >= 0x4345 && t <= 0x434e) {
            int wb = (t - 0x4344) * 10;
            if (maxWeightBonus < wb) maxWeightBonus = wb;
        }
        equipmentPtr++;
        loopCounter--;
    } while (loopCounter != 0);

    if (maxWeightBonus > 0 && maxWeightBonus <= 100) {
        weight2 = (float)(100 - maxWeightBonus) * weight2 * 0.01f;
    }
    float result = encumbrance + weight2;
    if (result > 32766.0f) result = 32766.0f;
    if (result < 0.0f) result = 0.0f;
    return (int)result;
}
