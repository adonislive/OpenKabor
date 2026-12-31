// 0x004963cb EQ_Main_ShowAltAbility
int ExecuteCmd(int nCmd, int Down, int keyId);  // ExecuteCmd -- the definer's C++ declaration; 0x0054050c

#include "EQ_Main.h"


void EQ_Main::ShowAltAbility(int abilityId)   // 0x004963cb
{
    if (abilityId > 0 && abilityId < 0xe3) {
        int originalTabId = AltAdvTab;
        int originalSlotId = AltAdvSelected;
        cacheAltAdvance(); // 0x00453976
        int tabIndex = 0;
        do {
            int slotIndex = 0;
            do {
                if (AltAdvList[tabIndex][slotIndex][0] == abilityId) {
                    if (tabIndex == 2) {
                        AltAdvTab = 0x193;
                    } else {
                        AltAdvTab = (tabIndex == 1) ? 0x192 : 0x191;
                    }
                    AltAdvSelected = (short)slotIndex;
                    cacheAltAdvance(); // 0x00453976
                    AltAdvWin.Changed = 0;
                    if (AltAdvWin.Visible != 0) {
                        if (AltAdvTab != originalTabId)
                            return;
                        if (originalSlotId != AltAdvSelected)
                            return;
                    }
                    ExecuteCmd(0x62, 1, 0);   // 0x0054050c
                    return;
                }
                slotIndex++;
            } while (slotIndex < 0x11);
            tabIndex++;
        } while (tabIndex <= 2);
    }
}
#pragma optimize("", on)
