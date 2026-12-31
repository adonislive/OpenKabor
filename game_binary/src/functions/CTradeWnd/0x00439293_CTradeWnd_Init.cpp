#include "CTradeWnd.h"
// 0x00439293 CTradeWnd_Init
// MMOBUGS's list's name only (EQClasses.h:4638, void Init(void); EQClasses.cpp:2861, between the constructor
// 0x004390da and Activate 0x004392c9, as this address sits in ours); Mac and PPC have no such name. Ours: MoveMoney,
// labelled CEverQuest_MoveMoney (CEverQuest::MoveMoney is another function, 0x00530fd3). It clears the trade array,
// both sides' money and the two ready states. Callers: the constructor 0x004390da, Activate 0x004392c9, Deactivate
// 0x004393a7, the way other windows call their Init.
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)
void CTradeWnd::Init()   // 0x00439293
{
    for (int j = 0; j < 16; j++)
        TradeArray[j] = 0;
    for (int i = 0; i < 4; i++) {
        HisMoneyAmount[i] = 0;
        MyMoneyAmount[i] = 0;
    }
    DisplayState = 0;
    AcceptState = 0;
}
