// EQ namespace - inline asm recovery from Ghidra assembly

#include "EQMisc.h"

// 0x004cda59 EQ_Item_Copper
// MMOBUGS's list names it (EQClasses.cpp:4372, int Copper(void)); Mac and PPC have none. Ours was ValueSRent_copper. It returns
// the copper part of the item's Cost (Cost % 10). Caller: ValueSRent 0x004cde45.
#include "EQ_Item.h"

int EQ_Item::Copper()   // 0x004cda59
{
    if (Cost <= 0) return 0;
    return Cost % 10;
}
