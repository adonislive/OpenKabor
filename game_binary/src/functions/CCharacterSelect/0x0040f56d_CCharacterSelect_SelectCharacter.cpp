#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include <string.h>  // strcpy (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include "CButtonWnd.h"
// 0x0040f56d CCharacterSelect_SelectCharacter

class CEverQuest;

extern "C" char g_0x005fb6b4[]; // appName
extern "C" char g_0x005fba28[]; // write value

extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(char*, char*, char*, char*, int, char*); // 0x005e3218 GetPrivateProfileStringA
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(char*, char*, char*, char*);             // 0x005e3224 WritePrivateProfileStringA


#include "CEverQuest.h"


#include "StringTable.h"





#include "EQPMInfo.h"
void CCharacterSelect::SelectCharacter(int characterIndex, int updateAppearance)   // 0x0040f56d
{
    char savedExploring = Explore;
    if (Explore)
        LeaveExplorationMode(); // 0x0040f445

    if (((CButtonWnd*)CharButton[SelectIndex])->IsEnabled) {
        if (characterIndex == 0x3e8) {
            characterIndex = SelectIndex + 1;
            if (characterIndex >= 8 || characterIndex < 0 || IsEmptyCharacterSlot(characterIndex))   // 0x0040f4c6
                characterIndex = 0;
        } else if (characterIndex == 0x3e9) {
            characterIndex = SelectIndex - 1;
            if (characterIndex >= 8) {
                characterIndex = 0;
            } else if (characterIndex < 0) {
                characterIndex = 7;
                while (IsEmptyCharacterSlot(characterIndex)) {   // 0x0040f4c6
                    characterIndex--;
                    if (characterIndex < 0) { characterIndex = 0; break; }
                }
            }
        } else if (characterIndex == 0x3ea) {
            char buf[32];
            GetPrivateProfileStringA(g_0x005fb6b4, "LastCharSel", "*NULL*", buf, 0x20, ".\\eqclient.ini");  // 0x005e3218; 0x005fc568; 0x005fb6d8, 0x005fbec0
            if (buf[0] == '*') {
                characterIndex = 0;
                WritePrivateProfileStringA(g_0x005fb6b4, "LastCharSel", g_0x005fba28, ".\\eqclient.ini");  // 0x005e3224; 0x005fc568; 0x005fb6d8
            } else {
                characterIndex = atoi(buf);  // 0x005c67f6
                if (characterIndex < 0 || characterIndex >= 8 || IsEmptyCharacterSlot(characterIndex)) {   // 0x0040f4c6
                    characterIndex = 0;
                    WritePrivateProfileStringA(g_0x005fb6b4, "LastCharSel", g_0x005fba28, ".\\eqclient.ini");  // 0x005e3224; 0x005fc568; 0x005fb6d8
                }
            }
        }

        if (characterIndex == 0 && IsEmptyCharacterSlot(0))   // 0x0040f4c6
            characterIndex = -1;
        SelectIndex = characterIndex;

        if (IsValidCharacterSelected()) { // 0x0040f4b0
            for (int i = 0; i < 8; i++) {
                if ((CButtonWnd*)CharButton[i])
                    ((CButtonWnd*)((CButtonWnd*)CharButton[i]))->SetCheck(i == SelectIndex); // 0x00595790
            }
        }

        if (g_pSelf != 0 && updateAppearance != 0) {
            if (IsValidCharacterSelected()) { // 0x0040f4b0
                strcpy(g_pSelf->Name,  // 0x005c63c0
                             g_pEverQuest->CharNames[SelectIndex]);
                g_pSelf->Class = g_pEverQuest->CharClasses[SelectIndex];
                g_pSelf->Level = g_pEverQuest->CharLevels[SelectIndex];
                g_pSelf->Deity = g_pEverQuest->CharDeities[SelectIndex];
                g_pSelf->ZoneId = g_pEverQuest->CharZoneIds[SelectIndex];
                g_pEverQuest->SetPlayerAppearanceFromPInfo(g_pSelf, SelectIndex, 1); // 0x0053b7dc
            } else {
                strcpy(g_pSelf->Name,  // 0x005c63c0
                             g_pStringTable->getString(STR_NEWBIE, 0)); // 0x007f9490; 0x00550efe
                g_pSelf->Class = CLASS_WARRIOR;
                g_pSelf->Level = 1;
                g_pDisplay->UpdateNameSprite(g_pSelf); // 0x004b0b8c
            }

            if ((int)g_pSelf->ActorInfo->LightInfo == 0) {
                int light = g_pDisplay->CreateUserLight( // 0x004a3d01
                                g_pDisplay->SmallLanternLight, g_pSelf, 0x4b);
                g_pSelf->ActorInfo->LightInfo = (void*)(light);
            }

            SetLoadZonePlayerLocation(); // 0x0040f858
            if (savedExploring)
                EnterExplorationMode(); // 0x0040f3f2
        }
    }
}
