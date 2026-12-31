#include "EQ_Item.h"
#include <string.h>  // memcpy (the real C runtime header)
#include "CTradeWnd.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"

#include "EQMisc.h"

class CEverQuest;


#include "StringTable.h"

#include "CEverQuest.h"


void CTradeWnd::AddEquipmentToHisTradeArray(EQ_Equipment* src)   // 0x00439933
{
    char active = Activated;
    if (active == 0) return;

    EQ_Equipment* p = (EQ_Equipment*)new EQ_Equipment();   // EQ_Equipment ctor 0x004cd7e8
    if (p == 0) return;

    memcpy(p, src, 0x168);  // 0x005c6c50

    if (p->ID == 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        ::operator delete(p);  // 0x005c63b3
        return;
    }
    if (p->Skill == 0xd) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        ::operator delete(p);  // 0x005c63b3
        return;
    }

    short slot = p->EquipSlot;
    EQ_Item** pslot;
    EQ_Equipment* e;
    int slotInContainer;
    int* sptr = &slotInContainer;
    unsigned char* cnt;

    if (slot < 8) {
        int idx = slot + 8;
        pslot = &this->TradeArray[idx];
        if (this->TradeArray[idx] != 0 && IsStackable(this->TradeArray[idx]) != 0   // 0x004f0bd4
            && p->ID == this->TradeArray[idx]->ID) {
            e = (EQ_Equipment*)this->TradeArray[idx];   // the same ID as an equipment item
            cnt = &e->StackCount;
            *cnt = (unsigned char)(*cnt + (char)p->StackCount);
            if (*cnt > 0x14) *cnt = 0x14;
        } else {
            goto assign_lbl;
        }
    } else {
        if (slot >= 0x190) goto delp_lbl;
        slotInContainer = (slot - 0x1e) % 10;
        {
            int idx = (slot - 0x1e) / 10 + 8;
            if (idx >= 0x10) goto delp_lbl;
            EQ_Item* container = this->TradeArray[idx];
            if (container == 0 || container->Type != 1) goto delp_lbl;
            pslot = &((EQ_Container*)container)->items[*sptr];
        }
        if (*pslot != 0 && IsStackable(*pslot) != 0   // 0x004f0bd4
            && p->ID == (*pslot)->ID) {
            e = (EQ_Equipment*)*pslot;   // the same ID as an equipment item
            cnt = &e->StackCount;
            *cnt = (unsigned char)(*cnt + (char)p->StackCount);
            if (*cnt > 0x14) *cnt = 0x14;
            goto delp_lbl;
        } else {
            goto assign2_lbl;
        }
    }

delp_lbl:
    ::operator delete(p);  // 0x005c63b3
upd_lbl:
    SetHisReadyTrade(0); // 0x00439f24
    return;

assign_lbl:
    {
        EQ_Item* ex = *pslot;
        if (ex != 0) ::operator delete(ex);  // 0x005c63b3
        *pslot = p;
    }
    goto upd_lbl;

assign2_lbl:
    {
        EQ_Item* ex = *pslot;
        if (ex != 0) ::operator delete(ex);  // 0x005c63b3
        *pslot = p;
    }
    goto upd_lbl;
}
