#include "CDisplay.h"
#include "EQMisc.h"   // g_CursorHotButtonIndex
extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4
extern "C" unsigned char g_0x007f6868[];   // container of the data around 0x007f6868
// 0x00496247 EQ_Main_DoAltAdvHotkey


#include "StringTable.h"
#include "EQ_Main.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"

#include "CEverQuest.h"


void EQ_Main::DoAltAdvHotkey()   // 0x00496247
{
    int zero = 0;
    int row = AltAdvTab;
    int col = AltAdvSelected;
    int AA_Id = AltAdvList[row - 0x191][col][0];
    if (AA_Id != zero) {
        AltAdvEntry* aaEntry = g_pAltAdvManager->Abilities[(short)AA_Id];
        if (aaEntry->ReuseTimer != zero) {
            CDisplay* disp = g_pDisplay;
            if (disp->CursorHasHotButton != (char)zero) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_PLEASE_PUT_DOWN_THE_ITEM_IN, (bool*)(zero)), 0xd, 1); // 0x007f9490; 0x00550efe
            } else {
                g_CursorHotButtonType = 4;   // 0x007f69f2
                g_CursorHotButtonIndex = (short)(AA_Id + 0x78);   // 0x007f69f4
                disp->CursorHasHotButton = 1;
            }
        } else {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_THAT_ABILITY_IS_ALWAYS_ON_AND, (bool*)(zero)), 0xd, 1); // 0x007f9490; 0x00550efe
        }
    }
}
