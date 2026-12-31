#include "CPlayerWnd.h"


// 0x0042edb8 CPlayerWnd_Init
// MMOBUGS's list's name only (EQClasses.h:3736, void Init(void), private; EQClasses.cpp:2444, between the constructor
// 0x0042ed15 and Activate 0x0042edc7, as this address sits in ours); Mac and PPC have no such name. Ours: Activate2.
// It zeroes LastUpdateTime and DrawLassoFlag. Callers: the constructor 0x0042ed15 and Activate 0x0042edc7, the way
// other windows call their Init.
void CPlayerWnd::Init()   // 0x0042edb8
{ LastUpdateTime = 0; DrawLassoFlag = 0; }
