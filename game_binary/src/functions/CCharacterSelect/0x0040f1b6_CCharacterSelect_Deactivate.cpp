#include "EQPlayer.h"
#include "CCharacterSelect.h"

// 0x0040f1b6 CCharacterSelect_Deactivate
#include "CEverQuest.h"
#include "CXWnd.h"
void CCharacterSelect::Deactivate()   // 0x0040f1b6
{
    if (LocationByClass) {
        g_pEverQuest->FreeSwitches(); // 0x00547286
    }
    if (Explore) {
        LeaveExplorationMode(); // 0x0040f445
    }
    Activated = 0;
    Show(0, 1); // 0x00572310
}
