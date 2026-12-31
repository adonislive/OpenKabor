#include <string.h>  // memcpy (the real C runtime header)
#include "CTradeWnd.h"

// 0x00439bcf CTradeWnd_AddContainerToHisTradeArray


class CEverQuest;


#include "StringTable.h"


#include "CEverQuest.h"

#include "EQ_Container.h"


void CTradeWnd::AddContainerToHisTradeArray(EQ_Container* src)
{
    char active = Activated;
    if (active == 0) return;

    EQ_Container* p = (EQ_Container*)0;
    if (src == p) return;

    p = new EQ_Container();   // EQ_Container ctor 0x004cd76f (delete: ~EQ_Container 0x004cd789)
    if (p == 0) return;

    memcpy(p, src, 0x114);  // 0x005c6c50

    if (p->ID == 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        delete p;
        return;
    }

    p->isOpen = 0;
    int i;
    for (i = 0; i < 10; i++)
        p->items[i] = 0;

    short slot = p->EquipSlot;
    if (slot < 8) {
        int idx = slot + 8;
        if (this->TradeArray[idx] != 0)
            ::operator delete(this->TradeArray[idx]);  // 0x005c63b3
        this->TradeArray[idx] = p;
    } else if (slot >= 0x190) {
        delete p;
    } else {
        delete p;
    }
    SetHisReadyTrade(0); // 0x00439f24
}
