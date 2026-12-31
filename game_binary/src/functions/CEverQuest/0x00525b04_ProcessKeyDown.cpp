#include "EQ_Guide.h"
#include "dinput.h"   // the DIK_ scan codes
#include "EQ_CharSelS.h"
#include "EQ_TextIO.h"
#include "CDisplay.h"
#include "CCharacterCreation.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
extern int g_0x00798760; // g_lastBackspaceTime
extern int g_0x00799738; // SHIFTisPressed
extern int g_0x0079973c; // CTRLisPressed
extern int g_0x00799740; // ALTisPressed
extern "C" int g_0x00799770; // languageId; C, decided for this address
#include "CSpellBookWnd.h"
// 0x00525b04 ProcessKeyDown  __cdecl void(int scanCode)
extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)
#include "EQ_Main.h"
extern "C" char g_0x0079856c;   // InChatMode (byte)

#include "CEverQuest.h"

#include "StringTable.h"
#include "EQMisc.h"   // g_bNewUI


extern "C" void ProcessNewUICharacterSelectKeys(int scanCode);   // 0x00525a91; ProcessNewUICharacterSelectKeys
extern "C" void ProcessNewUICharacterCreationKeys(int scanCode);   // 0x00525a7e
int __cdecl ConvertScanCodeToChar(int scanCode);   // definer's C++ declaration; 0x00524e76
int ExecuteCmd(int nCmd, int Down, int keyId);  // ExecuteCmd -- the definer's C++ declaration (was extern "C" void (int a, int b, int c)) // 0x0054050c
void __cdecl ProcessCharacterSelectKeys(int keyScanCode);   // definer's C++ declaration; 0x0052593a
void __cdecl SetKeymapKeystroke(int scanCode);   // definer's C++ declaration; 0x005256d1
int __cdecl ProcessMovementKeys(int keyCode, int charCode);   // definer's C++ declaration; 0x005257fa
void __cdecl ProcessChat(int key);   // definer's C++ declaration; 0x00547966

void __cdecl ProcessKeyDown(int scanCode)   // 0x00525b04
{
    if (g_bNewUI != 0) {
        if (g_pCharacterSelect != 0) {
            if (g_pCharacterSelect->Activated != 0) {
                ProcessNewUICharacterSelectKeys(scanCode);   // 0x00525a91
                return;
            }
            if (g_pCharacterCreation->IsInitialized != 0) {   // 0x0063d63c
                ProcessNewUICharacterCreationKeys(scanCode);   // 0x00525a7e
                return;
            }
        }
        if (g_pSpellBookWnd != 0) {
            g_pSpellBookWnd->HandleKeys(scanCode, 1); // 0x004346af
        }
    } else {
        if (g_pCharSelS != 0) {
            ProcessCharacterSelectKeys(scanCode);   // 0x0052593a
            return;
        }
        if (g_pEQMain->KeymapEditIndex != 0) {
            SetKeymapKeystroke(scanCode);   // 0x005256d1
            return;
        }
    }

    int charCode = ConvertScanCodeToChar(scanCode);   // 0x00524e76
    switch (scanCode) {
    case DIK_ESCAPE:
        charCode |= -1;
        ExecuteCmd(0xc8, 1, 0);   // 0x0054050c; HONEST value restored (fake had 2 to shrink the const pool)
        break;
    case DIK_BACK:
        if (g_pEverQuest->TypingMode() == 2) { // 0x0054042d
            g_0x00798760 = g_pDisplay->GameTimeMs;
            charCode |= -1;
            ExecuteCmd(0xcd, 1, 0);   // 0x0054050c
        }
        break;
    case DIK_RETURN:
        charCode = 0xd;   // RESTORED to the honest value (fake had 0xc to suppress the 0xd pool)
        if ((g_pEverQuest->TypingMode() == 0 || // 0x0054042d
             g_pEverQuest->TypingMode() == 2) && // 0x0054042d
            (charCode |= -1, g_LocaleIndex == 0)) {
            ExecuteCmd(0xce, 1, 0);   // 0x0054050c
        }
        break;
    case DIK_G:
        if (g_bNewUI == 0 && g_pSelf != 0 &&
            (char)g_pSelf->IsGameMaster != 0 &&
            g_pEverQuest->TypingMode() == 0 && // 0x0054042d
            g_0x0079856c != 0 &&
            g_0x00799738 == 0 && g_0x00799740 == 0 && g_0x0079973c == 0) {
            EQ_Guide* guide = g_pGuide;
            charCode |= -1;
            if (guide->Active != 0) {
                if (guide->Page == 0) {
                    guide->Deactivate();
                } else if (guide->Page == 4) {
                    charCode = -1;
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_YOU_MAY_ONLY_LEAVE_THE_SOULMARK, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                } else {
                    charCode = -1;
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_YOU_MUST_BE_ON_THE_1ST, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                }
            } else {
                guide->Page = 0;
                g_pGuide->Activate();
            }
        }
        break;
    }

    if (g_0x00799738 != 0) ((unsigned char*)&scanCode)[3] |= 0x10;
    if (g_0x0079973c != 0) ((unsigned char*)&scanCode)[3] |= 0x20;
    if (g_0x00799740 != 0) ((unsigned char*)&scanCode)[3] |= 0x40;

    if (g_pEverQuest->TypingMode() == 0 || charCode == 0) { // 0x0054042d
        charCode = ProcessMovementKeys(scanCode, charCode);   // 0x005257fa
    }

    if (g_bNewUI == 0 && charCode != -1 &&
        g_pEverQuest->GameState == 5 &&
        (((g_pTextIO != 0 && g_pTextIO->InputActive != 0) ||
          (g_pEQMain != 0 &&
           ((g_pEQMain->Unknown98B84 != 0 ||
             g_pEQMain->SocialEditOpen != 0) ||
            g_pEQMain->CurrentScreen >= 8))) ||
         g_pEverQuest->TypingMode() != 0)) { // 0x0054042d
        ProcessChat(charCode);   // 0x00547966
    }
}
