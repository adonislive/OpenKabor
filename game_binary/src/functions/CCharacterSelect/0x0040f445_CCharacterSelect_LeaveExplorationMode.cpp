#include "EQ_CharSelS.h"
#include "EQPlayer.h"
#include "CDisplay.h"

// 0x0040f445 CCharacterSelect_LeaveExplorationMode
#include "CEverQuest.h"
#include "CCharacterSelect.h"
#include "CExploreModeWnd.h"
#include "CXWnd.h"
void CCharacterSelect::LeaveExplorationMode()   // 0x0040f445
{
    if (ExploreModeWnd) {
        ExploreModeWnd->Deactivate();
    }
    RemoveExplorationModePlayers(); // 0x0040fd65
    Explore = 0;
    g_pDisplay->AnimatePlayers = 0;
    EQPlayer* pSelf = g_pSelf;
    if (pSelf) {
        pSelf->MovementSpeedHeading = 0.0f;
        g_pSelf->MovementSpeed = 0.0f;
    }
    g_pEverQuest->SetupCharSelectCamera(); // 0x0053c7cd
    SelectCharacter(SelectIndex, 1); // 0x0040f56d
    ((CXWnd*)(this))->Show(1, 1); // 0x00572310
}
