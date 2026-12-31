#include "CLootWnd.h"
#include <time.h>  // time (the real C runtime header)
extern int g_0x00798730; // g_currentZoneTime
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x00426c53 CLootWnd::SlotLooted
// Diff direction: suppress first-iter peel (use for-loop) + force LEA+MOV[ESI] pattern (materialize &Item[index])
extern "C" int g_0x00798708[10];      // g_timerArray
extern "C" int g_0x007986e0[10];      // g_globalTimerTrackingArray



#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // g_WaitingForServerAck


void CLootWnd::SlotLooted(int slot)   // 0x00426c53
{
    int zero = 0;

    if (g_WaitingForServerAck > zero)
        g_WaitingForServerAck--;
    else
        g_WaitingForServerAck = zero;

    g_0x00798730++;
    if (g_0x00798730 > 9)
        g_0x00798730 = zero;

    g_0x00798708[g_0x00798730] = 8;
    int t = ((int)time((long*)(zero)));  // 0x005c664d
    g_0x007986e0[g_0x00798730] = t;

    if (slot < zero) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MAY_NOT_LOOT_THAT_ITEM, (bool*)(zero)), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }

    for (int index = 0; index < 30; index++) {
        if (slot == ItemSlotIndex[index]) {
            if (index < zero) return;
            EQ_Item** pItem = &Item[index];
            if ((int)*pItem == zero) return;
            ::operator delete(*pItem);  // 0x005c63b3
            *pItem = (EQ_Item*)zero;
            return;
        }
    }
}
