#include "CEverQuest.h"
#include "StringTable.h"   // the constants this file now names
#include "CConfirmationDialog.h"
#include "CCharacterSelect.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
// 0x0040f278 CCharacterSelect_WndNotification
#pragma optimize("y", off)
int CCharacterSelect::WndNotification(CXWnd* controlId, unsigned int notificationType, void* data)   // 0x0040f278
{
    if (notificationType == 1) {
        if ((int)controlId == (int)EnterWorldButton) {
            EnterWorld(); // 0x0040f391
        } else if ((int)controlId == (int)DeleteButton) {
            char buf[512];
            char* charName = g_pEverQuest->CharNames[SelectIndex];
            build_token_string_PARAM((char*)(buf), (int)(STR_ARE_YOU_ABSOLUTELY_SURE_YOU_WANT_TO_DELETE_CHARACTERSELECT), charName, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pConfirmationDialog->Activate(0x1b, 0x2710, buf); // 0x0063d5d4; 0x00415a80
            EnableButtons(0); // 0x0040f1f1
        } else if ((int)controlId == (int)QuitButton) {
            Quit(); // 0x0040f3e0
        } else if ((int)controlId == (int)ExploreButton) {
            if (!Explore) {
                EnterExplorationMode(); // 0x0040f3f2
            } else {
                LeaveExplorationMode(); // 0x0040f445
            }
        } else if ((int)controlId == (int)RotateButton) {
            Rotate ^= 1;
        } else {
            int i = 0;
            do {
                if ((int)controlId == (int)CharButton[i]) {
                    if (IsEmptyCharacterSlot(i)) {   // 0x0040f4c6
                        NewCharacterRequested = 1;
                    } else {
                        SelectCharacter(i, 1); // 0x0040f56d
                    }
                }
                i++;
            } while (i < 8);
        }
    }
    return 0;
}
#pragma optimize("y", on)
