#include "CEverQuest.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CDisplay.h"
extern "C" char g_0x0062a78c;
class CEQSuiteTextureLoader; extern "C" CEQSuiteTextureLoader g_0x00630398;
extern "C" int g_0x0063b3c4;
extern "C" unsigned char g_0x008092d8;   // g_bNewUI (EQMisc.h)
void __cdecl EmptyFunction(void);   // definer's C++ declaration; 0x0043777e

// 0x004a1465 CDisplay_ReloadUI

#include "StringTable.h"



#include "CEQSuiteTextureLoader.h"
#include "CXWndManager.h"
#include "EQMisc.h"   // g_bNewUI
#include "EQGfx_Dx8.h"   // t3dClearDeferred2DItems
// 0x004a1465
// Mac and PPC take bool (__ZN8CDisplay8ReloadUIEb). char is kept on purpose: as bool, its caller EQ_Character::DoPassageOfTime
// 0x004c131d converts its unsigned char g_bReloadWithINI and grows 5 bytes (0 of 4).
void CDisplay::ReloadUI(char useIniFile) {
    if (g_bNewUI != 1) return;
    g_UseIniFile = useIniFile;   // 0x0062a78c
    DeactivateMainUI();
    t3dClearDeferred2DItems();   // 0x007f990c
    g_DrawHandler.UnloadAllTextures(); // 0x00630398; 0x004198b5
    CleanUpNewUI();
    InitNewUI();
    if (g_pEverQuest->GameState == 2) {
        InitCharSelectUI();
    } else {
        InitGameUI();   // 0x004a60b5
    }
    EmptyFunction();   // 0x0043777e
    if (!g_pCXWndManager->IsAllValid()) { // 0x00809db4; 0x005a1390
        char* str = g_pStringTable->getString(STR_YOUR_XML_FILES_ARE_NOT_COMPATIBLE, 0); // 0x007f9490; 0x00550efe
        ((void (__cdecl *)(int, int))sprintf)((int)&g_0x0063b3c4, (int)str);  // 0x005c5f6c; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    }
    if (g_pEverQuest->GameState != 2) {
        ActivateMainUI(0);
    }
    g_UseIniFile = 1;   // 0x0062a78c
}
