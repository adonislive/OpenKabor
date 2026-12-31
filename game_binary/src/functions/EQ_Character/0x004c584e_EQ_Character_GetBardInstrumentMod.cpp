#include "EQ_Equipment.h"
#include "EQ_Item.h"
// 0x004c584e EQ_Character_GetBardInstrumentMod
// MMOBUGS's list (EQClasses.cpp:4225, right before CalculateBardSongMod 0x004c589a, as here) and PPC
// (GetBardInstrumentMod__12EQ_CharacterFs, the same signature) name it; ours was GetHighestBardSongModifier. It takes the
// best instrument modifier (BardValue) of the worn items for the skill.
// Key: re-read *slots after flag check to prevent CSE (generates redundant null check)

#include "EQ_Character.h"
// 0x004c584e

int EQ_Character::GetBardInstrumentMod(short skillId) {
    int maxMod = 0;
    EQ_Item** slots = &Inventory[1];
    for (int i = 20; i != 0; i--) {
        EQ_Item* item = (EQ_Item*)*slots;
        if (item != 0 && item->Type == 0) {
            EQ_Equipment* item2 = (EQ_Equipment*)*slots;
            if (item2) {
                short itemSkill = (short)item2->BardType;
                if (itemSkill == skillId || itemSkill == 0x33) {
                    int mod = item2->BardValue;
                    if (mod > maxMod)
                        maxMod = mod;
                }
            }
        }
        slots++;
    }
    return maxMod;
}
