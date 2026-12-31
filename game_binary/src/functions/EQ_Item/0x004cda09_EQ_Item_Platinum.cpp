// EQ namespace - inline asm recovery from Ghidra assembly

#include "EQMisc.h"

// 0x004cda09 EQ_Item_Platinum
// MMOBUGS's list names it (EQClasses.cpp:4363, int Platinum(void), the first of the four coins, as here); Mac and PPC have none.
// Ours was ValueSRent_plat. It returns the platinum part of the item's Cost (Cost / 1000). Caller: ValueSRent 0x004cde45.
#include "EQ_Item.h"

int EQ_Item::Platinum()   // 0x004cda09
{
    if (Cost <= 0) return 0;
    return Cost / 1000;
}
