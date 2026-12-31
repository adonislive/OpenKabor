// EQ namespace - inline asm recovery from Ghidra assembly

#include "EQMisc.h"

// 0x004cda1f EQ_Item_Gold
// MMOBUGS's list names it (EQClasses.cpp:4366, int Gold(void)); Mac and PPC have none. Ours was ValueSRent_gold. It returns the
// gold part of the item's Cost ((Cost % 1000) / 100). Caller: ValueSRent 0x004cde45.
#include "EQ_Item.h"

int EQ_Item::Gold()   // 0x004cda1f
{
    if (Cost <= 0) return 0;
    return (Cost % 1000) / 100;
}
