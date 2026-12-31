#include "EQ_CharCreateS.h"
#include "dinput.h"   // the DIK_ scan codes
#include "CEverQuest.h"
#include "EQ_CharSelS.h"
#include "CCharacterSelect.h"
// 0x0052593a ProcessCharacterSelectKeys

extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)

int __cdecl ConvertScanCodeToChar(int scanCode);   // definer's C++ declaration; 0x00524e76
void __cdecl ProcessName(int keyCode);   // definer's C++ declaration; 0x0055a3d6

#include "CDisplay.h"
#include "EQMisc.h"   // g_bNewUI

void __cdecl ProcessCharacterSelectKeys(int keyScanCode)   // 0x0052593a
{
    CCharacterSelect* cs = g_pCharacterSelect;
    if (g_bNewUI != 0 && cs == 0)
        return;

    switch (keyScanCode) {
    case DIK_ESCAPE:
        if (g_bNewUI) {
            cs->Quit();   // Quit ; 0x0040f3e0
        } else {
            if (g_pCharCreateS != 0 && g_pCharCreateS->WaitingForApproval == 0) {
                g_pCharCreateS->CreationState = 0;
                g_pCharCreateS->ExitRequested = 1;
                g_pCharCreateS->NeedsFullRedraw = 1;
                g_pDisplay->SetViewAngle(0x5a); // 0x004acaa6
            } else {
                g_pCharSelS->QuitRequested = 1;
            }
        }
        break;
    case DIK_RETURN:
    case DIK_NUMPADENTER:
        if (g_pEverQuest->GameState != 2) {
            if (g_bNewUI) {
                cs->EnterWorld();   // EnterWorld // 0x0040f391
            } else {
                g_pCharSelS->EnterWorldRequested = 1;
            }
        }
        break;
    case DIK_UP:
    case DIK_DOWN:
        if (g_pEverQuest->GameState != 2) {
            if (keyScanCode == DIK_DOWN) {
                if (g_bNewUI) (cs)->SelectCharacter(0x3e8, 1); // 0x0040f56d
                else g_pCharSelS->SelectCharacter(0x3e8, 1); // 0x0044965f
            } else {
                if (g_bNewUI) (cs)->SelectCharacter(0x3e9, 1); // 0x0040f56d
                else g_pCharSelS->SelectCharacter(0x3e9, 1); // 0x0044965f
            }
        }
        break;
    }

    int keyChar = ConvertScanCodeToChar(keyScanCode);   // 0x00524e76
    if (g_pEverQuest->GameState == 2 && g_pCharCreateS != 0
            && g_pCharCreateS->Page == 0) {
        ProcessName(keyChar);   // 0x0055a3d6
    }
}
