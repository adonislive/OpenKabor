class EQ_Main;
extern int g_0x00799738; // SHIFTisPressed
extern int g_0x0079973c; // CTRLisPressed
extern int g_0x00799740; // ALTisPressed
// 0x005256d1 SetKeymapKeystroke  __cdecl void(int scanCode)
#include "EQMisc.h"   // g_PrimaryKeyMap, g_AlternateKeyMap
#include "dinput.h"   // the DIK_ scan codes
extern "C" int g_0x007cd84c[];   // ptr_PrimaryKeyMap[0]
extern "C" int g_0x007cdc4c[];   // ptr_AlternateKeyMap[0]

#include "CEverQuest.h"
#include "EQ_Main.h"

#include "StringTable.h"

extern "C" void writeKeyMapToIni(int idx, int scanCode, int useAlt);  // 0x0052505a (cdecl)

void __cdecl SetKeymapKeystroke(int scanCode)   // 0x005256d1
{
    int isValid = g_pEverQuest->IsValidKeyMap(scanCode); // 0x00524e4c
    if (isValid == 0 && scanCode != 1) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_THAT_KEY_IS_USED_BY_EVERQUEST, 0), 0xf, 1); // 0x007f9490; 0x00550efe
        return;
    }
    switch (scanCode) {
    case DIK_LCONTROL:
    case DIK_LSHIFT:
    case DIK_RSHIFT:
    case DIK_LMENU:
    case DIK_RCONTROL:
    case DIK_RMENU:
        scanCode = -1;
        break;
    }
    if (scanCode != -1) {
        EQ_Main* eqMain;
        if (scanCode == 1) {
            eqMain = g_pEQMain;
            if (eqMain->KeymapEditAlternate == 0) {
                g_PrimaryKeyMap[eqMain->KeymapEditIndex] = -1;   // 0x007cd84c
                writeKeyMapToIni(eqMain->KeymapEditIndex, -1, 0);   // 0x0052505a
            } else {
                g_AlternateKeyMap[eqMain->KeymapEditIndex] = -1;   // 0x007cdc4c
                writeKeyMapToIni(eqMain->KeymapEditIndex, -1, 1);   // 0x0052505a
            }
        } else {
            if (g_0x0079973c != 0) scanCode |= 0x20000000;
            if (g_0x00799738 != 0) scanCode |= 0x10000000;
            if (g_0x00799740 != 0) scanCode |= 0x40000000;
            eqMain = g_pEQMain;
            if (eqMain->KeymapEditAlternate == 0) {
                g_PrimaryKeyMap[eqMain->KeymapEditIndex] = scanCode;   // 0x007cd84c
                writeKeyMapToIni(eqMain->KeymapEditIndex, scanCode, 0);   // 0x0052505a
            } else {
                g_AlternateKeyMap[eqMain->KeymapEditIndex] = scanCode;   // 0x007cdc4c
                writeKeyMapToIni(eqMain->KeymapEditIndex, scanCode, 1);   // 0x0052505a
            }
        }
        g_pEQMain->KeymapEditIndex = 0;
    }
}
