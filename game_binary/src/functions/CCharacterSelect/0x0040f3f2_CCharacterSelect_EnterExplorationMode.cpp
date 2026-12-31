#include "EQPlayer.h"
#include "CExploreModeWnd.h"
#include "CDisplay.h"

// 0x0040f3f2 CCharacterSelect_EnterExplorationMode
#include "CXWnd.h"
#include "CCharacterSelect.h"
void CCharacterSelect::EnterExplorationMode()   // 0x0040f3f2
{
    if (Explore) {
        LeaveExplorationMode(); // 0x0040f445
    }
    Explore = 1;
    g_pDisplay->AnimatePlayers = 1;
    g_pDisplay->SwitchToDefaultCameraMode();
    CreateExplorationModePlayers(); // 0x0040fc71
    Show(0, 1); // 0x00572310
    if (ExploreModeWnd) {
        ExploreModeWnd->Activate(); // 0x00419d5d
    }
}
