#include "EQ_Container.h"
// 0x00426a15 CLootWnd_AddContainerToLootArray
// Mac (__ZN8CLootWnd23AddContainerToLootArrayEP12EQ_Container), PPC (AddContainerToLootArray__8CLootWndFP12EQ_Container)
// and MMOBUGS's list (EQClasses.h:2786, (EQ_Item*)); ours: ProcessLootContainer. While the window is open it copies a bag
// (0x114 bytes), closed and emptied, into the first free loot slot. Callers: msg_send_corpse_con 0x004df3ab,
// HandleWorldMessage 0x004e829f.
// Twin: 0x00439a99 CTradeWnd_AddNoteToHisTradeArray. new+memcpy+check 0xb4, slot loop.

#include <string.h>  // memcpy (the real C runtime header)

class CEverQuest;


#include "StringTable.h"


#include "CEverQuest.h"



#include "CLootWnd.h"
void CLootWnd::AddContainerToLootArray(EQ_Container* src)   // 0x00426a15
{
    char isActive = Activated;
    if (isActive == 0) return;

    EQ_Container* obj = (EQ_Container*)0;
    if (src == obj) return;

    obj = new EQ_Container();
    if (obj == 0) return;

    memcpy(obj, src, 0x114);  // 0x005c6c50

    if (obj->ID == 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        delete obj;
        return;
    }

    obj->isOpen = 0;
    EQ_Item** dp = &obj->items[0];
    for (int n = 10; n != 0; n--) {
        *dp++ = 0;
    }

    int idx = 0;
    for (; idx < 0x1e; idx++) {
        if (ItemSlotIndex[idx] == -1) {
            ItemSlotIndex[idx] = (int)obj->EquipSlot;
            Item[idx] = obj;
            break;
        }
    }
}
