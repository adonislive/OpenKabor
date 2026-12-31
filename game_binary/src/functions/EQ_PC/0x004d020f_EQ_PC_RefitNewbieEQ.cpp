// 0x004d020f EQ_PC_RefitNewbieEQ - real C++
// thiscall (this=ECX), 0 stack args, RET. Flags fan-out + switch on field_8c.

#include "EQ_PC.h"
// 0x004d020f

void EQ_PC::RefitNewbieEQ()
{
    unsigned char level = Level;
    if (level >= 10 || Unknown0D14 != 0) {
        unsigned int flags = RefitNewbieEQFlags;
        if (flags != 0) {
            if (flags & 1)    InventoryItemId[25] = 0x5078;
            if (flags & 2)    InventoryItemId[26] = 0x5193;
            if (flags & 4)    InventoryItemId[27] = 0x5194;
            if (flags & 8)    InventoryItemId[28] = 0x6fba;
            if (flags & 0x10) InventoryItemId[29] = 0x6a81;
            if (flags & 0x20) { InventoryItemId[24] = 0x56b6; return; }
        } else {
            if (level <= 3) {
                InventoryItemId[22] = 0x2707;
                InventoryItemState[22].BuffType = 1;
                InventoryItemState[22].Modifier = 0x14;
                InventoryItemState[22].Ticks = 1;
                InventoryItemId[23] = 0x2706;
                InventoryItemState[23].BuffType = 1;
                InventoryItemState[23].Modifier = 0x14;
                InventoryItemState[23].Ticks = 1;
                switch (Class) {
                case CLASS_WARRIOR:  InventoryItemId[24] = 0x270e; return;
                case CLASS_CLERIC:  InventoryItemId[24] = 9999;  return;
                case CLASS_PALADIN:  InventoryItemId[24] = 0x270e; return;
                case CLASS_RANGER:  InventoryItemId[24] = 0x270e; return;
                case CLASS_SHADOWKNIGHT:  InventoryItemId[24] = 0x270e; return;
                case CLASS_DRUID:  InventoryItemId[24] = 9999;  return;
                case CLASS_BARD:  InventoryItemId[24] = 0x270e; return;
                case CLASS_ROGUE:  InventoryItemId[24] = 0x270d; break;
                case CLASS_SHAMAN: InventoryItemId[24] = 9999;  return;
                case CLASS_NECROMANCER: InventoryItemId[24] = 0x270d; break;
                case CLASS_WIZARD: InventoryItemId[24] = 0x270d; break;
                case CLASS_MAGICIAN: InventoryItemId[24] = 0x270d; break;
                case CLASS_ENCHANTER: InventoryItemId[24] = 0x270d; break;
                case CLASS_BEASTLORD: InventoryItemId[24] = 0x270d; break;
                }
            }
        }
    }
}
