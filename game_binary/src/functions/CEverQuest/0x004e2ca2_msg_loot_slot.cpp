#include "EQ_HSlider2.h"
#include "Packets.h"   // loot_msg, message 0x40A0
#include "EQ_HSlider.h"
#include <time.h>  // time (the real C runtime header)
extern int g_0x00798730; // g_currentZoneTime
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
#include "CLootWnd.h"
// 0x004e2ca2 msg_loot_slot __cdecl
extern "C" unsigned char g_0x008092d8;     // is_new_ui
#include "EQ_Main.h"
extern "C" int  g_0x00798708[];   // g_timerArray
extern "C" int  g_0x007986e0[];   // globalTimerTrackingArray



#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_bNewUI

extern "C" void __cdecl msg_loot_slot(loot_msg* msg)   // 0x004e2ca2; message 0x40A0
{
    if (g_bNewUI != 0) {
        g_pLootWnd->SlotLooted((int)msg->slot); // 0x00426c53
    } else {
        if (g_pEQMain != 0) {
            int one = 1;
            if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0) {
                g_pHSlider2->Deactivate();
            }
            if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
                g_pHSlider->Cancelled = one;
                g_pHSlider->Deactivate();
            }
            if (g_WaitingForServerAck > 0)
                g_WaitingForServerAck = g_WaitingForServerAck - 1;
            else
                g_WaitingForServerAck = 0;
            g_0x00798730 = g_0x00798730 + 1;
            if (9 < g_0x00798730)
                g_0x00798730 = 0;
            g_0x00798708[g_0x00798730] = 8;
            g_0x007986e0[g_0x00798730] = time(0);  // 0x005c664d
            short slot = msg->slot;
            if (slot < 0) {
                g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
                    (int)g_pStringTable->getString((unsigned long)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(STR_YOU_MAY_NOT_LOOT_THAT_ITEM)))))))))))), 0)), 0x111, one); // 0x007f9490; 0x00550efe
                if (g_bNewUI == 0)
                    g_pEQMain->LootReady = one;
            } else {
                EQ_Main* eq = g_pEQMain;
                int slotIndex = 0;
                for (; slotIndex < 0x1e; slotIndex++) {
                    if (slot == eq->LootSlots[slotIndex]) {
                        if ((short)slotIndex >= 0) {
                            void* item = eq->ItemList[(short)slotIndex];
                            if (item != 0) {
                                ::operator delete(item);  // 0x005c63b3
                                g_pEQMain->ItemList[(short)slotIndex] = 0;
                            }
                        }
                        break;
                    }
                }
                eq = g_pEQMain;
                eq->LootReady = one;
                eq = g_pEQMain;
                eq->NeedsRedraw = one;
            }
        }
    }
}
