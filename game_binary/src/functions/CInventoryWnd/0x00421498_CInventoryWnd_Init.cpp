#include "CDisplay.h"
#include "CInventoryWnd.h"

// 0x00421498 CInventoryWnd_Init
// MMOBUGS's list (EQClasses.h:2438); Mac and PPC don't have it; ours: UpdateInventoryWindowTimer. It sets LastUpdateTime
// to the game time. Caller: the constructor CInventoryWnd 0x0042128f.
void CInventoryWnd::Init()   // 0x00421498
{
    LastUpdateTime = g_pDisplay->GameTimeMs;
}
