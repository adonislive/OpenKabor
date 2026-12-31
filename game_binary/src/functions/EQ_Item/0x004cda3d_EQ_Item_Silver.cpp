// EQ namespace - inline asm recovery from Ghidra assembly

#include "EQMisc.h"

// 0x004cda3d EQ_Item_Silver
// MMOBUGS's list names it (EQClasses.cpp:4369, int Silver(void)); Mac and PPC have none. Ours was ValueSRent_silver. It returns
// the silver part of the item's Cost ((Cost % 100) / 10). Caller: ValueSRent 0x004cde45.
#include "EQ_Item.h"

int EQ_Item::Silver()   // 0x004cda3d
{
    if (Cost <= 0) return 0;
    return (Cost % 100) / 10;
}
