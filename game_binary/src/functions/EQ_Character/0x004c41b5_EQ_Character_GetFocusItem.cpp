#include "EQ_Item.h"
#include "EQ_Equipment.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
extern int g_0x00606868[];   // an int[255] table {0xfe, 0...}; its elements [0x21] 0x006068ec, [0x47] 0x00606984, [0x4f] 0x006069a4 were spelled as their own ints (data H)
// 0x004c41b5 EQ_Character_GetFocusItem
// Its spell is const EQ_Spell*, as Mac, PPC and MMOBUGS (EQClasses.cpp:4198) declare it (ours was EQ_Spell*); it returns
// EQ_Equipment*, as MMOBUGS declares it (ours returned EQ_Item*).
// __thiscall, 2 stack params (spell, focusAttributeId), RET 8

extern "C" bool IsValidSpellIndex(int);  // 0x004d79ea; IsValidSpellIndex (cdecl)


#include "EQ_Character.h"
// 0x004c41b5

EQ_Equipment* EQ_Character::GetFocusItem(const EQ_Spell* spell, int focusAttributeId)
{
    if (g_0x00606868[0x4f] == 0xfe) {      // 0x006069a4
        g_0x00606868[0x4f] = 0;            // 0x006069a4
        g_0x00606868[0] = 0x4f;
        g_0x00606868[0x47] = 0x21;         // 0x00606984
        g_0x00606868[0x21] = 0x47;         // 0x006068ec
    }

    unsigned char characterClass;
    if (spell == 0 ||
        (characterClass = Class, characterClass == CLASS_BARD) ||
        characterClass == CLASS_WARRIOR || characterClass == CLASS_ROGUE || characterClass == CLASS_MONK) {
        return 0;
    }

    EQ_Equipment* bestFocusItem = 0;
    int bestFocusValue = 0;
    EQ_Item** currentSkillPtr = &Inventory[1];
    int remainingSlots = 0x14;
    do {
        EQ_Equipment* itemPtr = (EQ_Equipment*)*currentSkillPtr;
        if (itemPtr != 0 && itemPtr->Type == 0) {
            int spellIndex = itemPtr->FocusSpellId;
            if (IsValidSpellIndex(spellIndex)) {   // 0x004d79ea
                EQ_Spell* focusSpell;
                if (spellIndex < 0 || spellIndex >= 0xfa0)
                    focusSpell = g_pSpellManager->DefaultSpell;
                else
                    focusSpell = g_pSpellManager->Spells[spellIndex];
                if (focusSpell != 0 &&
                    focusSpell->Attrib[0] == focusAttributeId &&
                    (focusSpell->Base[0] > bestFocusValue || bestFocusItem == 0) &&
                    DoesSpellMatchFocusFilters(spell, focusSpell)) {
                    bestFocusValue = focusSpell->Base[0];
                    bestFocusItem = itemPtr;
                }
            }
        }
        currentSkillPtr += 1;
        remainingSlots--;
    } while (remainingSlots != 0);
    return bestFocusItem;
}
