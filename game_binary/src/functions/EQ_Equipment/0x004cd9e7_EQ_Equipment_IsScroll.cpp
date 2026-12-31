// EQ namespace - inline asm recovery from Ghidra assembly

#include "EQMisc.h"

// 0x004cd9e7 EQ_Equipment_IsScroll
#include "EQ_Equipment.h"

int EQ_Equipment::IsScroll()   // 0x004cd9e7
{
    if (Skill >= 0x14 && Skill < 0x17)
        return 1;
    return 0;
}
