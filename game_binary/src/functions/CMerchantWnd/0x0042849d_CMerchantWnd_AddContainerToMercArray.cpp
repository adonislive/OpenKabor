// COMPILE_FLAGS: /O1 /EHa
// 0x0042849d CMerchantWnd::AddContainerToMercArray (216 bytes)
// Twin: 0x00439bcf CTradeWnd_AddContainerToHisTradeArray

#include <string.h>  // memcpy (the real C runtime header)
class CEverQuest;


#include "StringTable.h"

#include "CEverQuest.h"

#include "EQ_Container.h"


#include "CMerchantWnd.h"
void CMerchantWnd::AddContainerToMercArray(EQ_Container* src)   // 0x0042849d
{
    char active = Activated;
    if (active == 0) return;

    EQ_Container* p = (EQ_Container*)0;
    if (src == p) return;

    p = new EQ_Container();   // EQ_Container ctor 0x004cd76f (delete p below: ~EQ_Container 0x004cd789)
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
    if (slot >= 0 && slot <= 0x50) {
        Items[slot] = p;
        return;
    }
    delete p;
}
