#include "CDisplay.h"
#include "CTradeWnd.h"
#include "EQ_Item.h"

#include "EQ_PC.h"
#include "EQPlayer.h"



#include "StringTable.h"

#include "CEverQuest.h"


#include "EQMisc.h"

// 0x00439d48 CTradeWnd_DropItemIntoTrade
#include "CInvSlotMgr.h"
void CTradeWnd::DropItemIntoTrade()   // 0x00439d48
{
    int result = -1;
    int limit;

    if (g_pTradeTarget->Type == 0) {
        if (CanDrop((EQ_Item*)(g_pCharInfo->Inventory[0]), (int)(1)) == 0)
            return;
        limit = 8;
    } else {
        limit = 4;
    }

    if (IsStackable(g_pCharInfo->Inventory[0])) {   // 0x004f0bd4
        for (int i = 0; i < limit; i++) {
            EQ_Item** pc = &g_pCharInfo->Inventory[0];
            EQ_Item* item = *pc;
            if (item == 0) break;
            if (TradeArray[i] != 0 && item->ID == (TradeArray[i])->ID) {
                if (SwapCombine(pc, &TradeArray[i], (short)(0), (short)(0xbb8 + i)))
                    result = i;
            }
        }
    }

    if (g_pCharInfo->Inventory[0] != 0) {
        for (int i = 0; i < limit; i++) {
            if (g_pCharInfo->Inventory[0] == 0) break;
            if (TradeArray[i] == 0) {
                g_pInvSlotMgr->MoveItem(0, 0xbb8 + i, 0, 1);   // 0x0063d6b4
                result = i;
            }
        }
    }

    if (result == -1) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ALL_YOUR_TRADE_SLOTS_ARE_FULL, 0), 0xa, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    } else {
        SetHisReadyTrade(0); // 0x00439f24
    }

    if (g_pCharInfo->Inventory[0] != 0)
        g_pDisplay->CursorHasItem = 1;
    else
        g_pDisplay->CursorHasItem = 0;
}
