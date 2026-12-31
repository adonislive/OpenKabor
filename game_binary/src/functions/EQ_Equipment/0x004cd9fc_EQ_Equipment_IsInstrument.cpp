// EQ namespace - inline asm recovery from Ghidra assembly

#include "EQMisc.h"

// 0x004cd9fc EQ_Equipment_IsInstrument
#include "EQ_Equipment.h"

int EQ_Equipment::IsInstrument()   // 0x004cd9fc
{
    return BardType != 0;
}
