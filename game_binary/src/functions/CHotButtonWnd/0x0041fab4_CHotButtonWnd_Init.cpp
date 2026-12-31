#include "CDisplay.h"
#include "CHotButtonWnd.h"

// 0x0041fab4 CHotButtonWnd_Init
// MMOBUGS's list's name only (EQClasses.h:2315, void Init(void)); Mac and PPC have no such name. Ours: Activate_Timer. It sets
// Timer to the game time. Callers: the constructor 0x0041f8ed and Activate 0x0041fac6.
void CHotButtonWnd::Init()   // 0x0041fab4
{
    Timer = g_pDisplay->GameTimeMs;
}
