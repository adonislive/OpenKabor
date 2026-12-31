// EQ namespace - inline asm recovery from Ghidra assembly


#include "EQMisc.h"

// 0x004262f9 CLootWnd_Init
// MMOBUGS's list (EQClasses.h:2802); Mac and PPC don't have it; ours: DoLoot_Reset (its label said EQ_Main). It clears
// Timer and IsDone. Callers: the constructor CLootWnd 0x004261b9 and Activate 0x00426308.
#include "CLootWnd.h"
void CLootWnd::Init()   // 0x004262f9
{
    Timer = 0;
    IsDone = 0;
}
