#include "CTrainWnd.h"

// 0x0043a829 CTrainWnd_SwapSkill
// MMOBUGS's list's name (EQClasses.cpp:2933, between SkillValue 0x0043a805 and SortNames 0x0043a877, where 0x0043a829 sits in our order); Mac
// and PPC have no name for it. It swaps two rows of the trainer's skill list. Ours was SwapArrayElements. Callers:
// SortNames 0x0043a877 and SortSkillsByValue 0x0043a929.

extern "C" void* __cdecl memcpy(void*, const void*, int);


#pragma optimize("y", off)
void CTrainWnd::SwapSkill(int index1, int index2)   // 0x0043a829
{
    TrainSkillEntry temp;
    TrainSkillEntry* elem1 = &Skills[index1];
    memcpy(&temp, elem1, sizeof(temp));   // rows copied with memcpy on purpose: eqgame calls memcpy here (measured: a row assignment inlines rep movsd and changes the code)
    TrainSkillEntry* elem2 = &Skills[index2];
    memcpy(elem1, elem2, sizeof(temp));
    memcpy(elem2, &temp, sizeof(temp));
}
#pragma optimize("", on)
