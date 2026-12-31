class EQPlayer;
#include "EQPlayer.h"
// 0x0044965f EQ_CharSelS_SelectCharacter


#include <stdlib.h>  // atoi (the real C runtime header)
#include <string.h>  // strcmp (the real C runtime header)
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, unsigned long, const char*); // 0x005e3218 GetPrivateProfileStringA
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);                                 // 0x005e3224 WritePrivateProfileStringA
}

#include "CDisplay.h"


#include "CEverQuest.h"



#include "EQ_CharSelS.h"
extern "C" char g_0x005fba28[];   // 0x005fba28
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4
void EQ_CharSelS::SelectCharacter(int index, int updateAppearance)   // 0x0044965f
{
    char iniValue[32];
    short selected;
    EQ_CharSelS* selfAddr = this;

    if (index == 1000) {
        index = SelectedCharacter + 1;
        if (index >= 8 || index < 0 ||
            strcmp(g_pEverQuest->CharNames[index], "<none>") == 0) {  // 0x005c6940; 0x005fc560
            index = 0;
        }
    }
    else if (index == 0x3e9) {
        int r = 0;
        index = SelectedCharacter - 1;
        if (index >= 8) {
            index = 0;
            if (strcmp(g_pEverQuest->CharNames[0], "<none>") == 0)  // 0x005c6940; 0x005fc560
                index = -1;
            goto L_e0;
        }
        if (index < 0) {
            index = 7;
            if (strcmp(g_pEverQuest->CharNames[index], "<none>") != 0)  // 0x005c6940; 0x005fc560
                goto L_dup;
            while (r == 0) {
                index = index - 1;
                if (index < 0) { index = 0; goto L_join; }
                r = strcmp(g_pEverQuest->CharNames[index], "<none>");  // 0x005c6940; 0x005fc560
            }
L_join:
            goto L_bb;
        }
        goto L_bb;
    }
    else {
        if (index == 0x3ea) {
            GetPrivateProfileStringA(g_0x005fb6b4, "LastCharSel", "*NULL*", // 0x005e3218; 0x005fb6b4; 0x005fc568; 0x005fbec0
                         iniValue, 0x20, ".\\eqclient.ini");   // 0x005fb6d8
            if (iniValue[0] == '*') {
                index = 0;
                WritePrivateProfileStringA(g_0x005fb6b4, "LastCharSel", // 0x005e3224; 0x005fb6b4; 0x005fc568
                             g_0x005fba28, ".\\eqclient.ini");   // 0x005fba28; 0x005fb6d8
                if (strcmp(g_pEverQuest->CharNames[0], "<none>") == 0)  // 0x005c6940; 0x005fc560
                    index = -1;
                goto L_e0;
            }
            index = atoi(iniValue);  // 0x005c67f6
            if (index < 0 || index >= 8 ||
                strcmp(g_pEverQuest->CharNames[index], "<none>") == 0) {  // 0x005c6940; 0x005fc560
                index = 0;
                WritePrivateProfileStringA(g_0x005fb6b4, "LastCharSel", // 0x005e3224; 0x005fb6b4; 0x005fc568
                             g_0x005fba28, ".\\eqclient.ini");   // 0x005fba28; 0x005fb6d8
            }
        }
    }

L_bb:
    if (index != 0) goto L_e0;
    if (strcmp(g_pEverQuest->CharNames[0], "<none>") == 0)  // 0x005c6940; 0x005fc560
        index = -1;
L_dup:
    selected = (short)index;
    selfAddr->SelectedCharacter = selected;
    goto L_e1;
L_e0:
    selected = (short)index;
    selfAddr->SelectedCharacter = selected;
L_e1:
    if (updateAppearance != 0 && selected >= 0) {
        g_pEverQuest->SetPlayerAppearanceFromPInfo(g_pSelf, selected, 1); // 0x0053b7dc
        CEverQuest* gb = g_pEverQuest;
        int iv = selfAddr->SelectedCharacter;
        char isEvil = selfAddr->IsEvil( // 0x00449893
            gb->CharRaces[iv],
            gb->CharClasses[iv],
            gb->CharDeities[iv]);
        if (isEvil) {
            g_pSelf->Y = 0.0f;
            g_pSelf->X = -315.0f;
            g_pSelf->Z = 6.0f;
        } else {
            g_pSelf->Y = 0.0f;
            g_pSelf->X = 0.0f;
            g_pSelf->Z = 7.0f;
        }
        g_pDisplay->UpdatePlayerActor(g_pSelf); // 0x004af76e
    }
}























