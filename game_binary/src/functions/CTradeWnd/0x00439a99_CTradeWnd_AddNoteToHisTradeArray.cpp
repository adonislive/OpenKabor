#include "EQ_Item.h"
#include "EQ_Note.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <string.h>  // memcpy (the real C runtime header)
#include "CTradeWnd.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
// 0x00439a99 CTradeWnd_AddNoteToHisTradeArray


class CEverQuest;


#include "StringTable.h"


#include "CEverQuest.h"



void CTradeWnd::AddNoteToHisTradeArray(EQ_Note* src)
{
    char active = (char)Activated;
    if (active == 0) return;

    EQ_Note* p = (EQ_Note*)0;
    if (src == p) return;

    p = (EQ_Note*)new EQ_Note();   /* 0x004ce443 */
    if (p == 0) return;

    memcpy(p, src, 0x108);  // 0x005c6c50

    if (p->ID == 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        ((UdpLibrary::UdpManager*)p)->ProcessIcmpErrors();   /* 0x0043777e */
        delete p;
        return;
    }

    short slot = p->EquipSlot;
    if (slot < 8) {
        int idx = slot + 8;
        if (this->TradeArray[idx] != 0)
            ::operator delete(this->TradeArray[idx]);  // 0x005c63b3
        this->TradeArray[idx] = p;
    } else if (slot < 0x190) {
        int slotInContainer;
        int containerIdx;
        int* sptr = &slotInContainer;
        slotInContainer = (slot - 0x1e) % 10;
        containerIdx = (slot - 0x1e) / 10 + 8;
        if (containerIdx < 0x10) {
            EQ_Item* container = this->TradeArray[containerIdx];
            if (container != 0 && container->Type == 1) {
                EQ_Item** slotPtr = &((EQ_Container*)container)->items[*sptr];
                if (*slotPtr != 0)
                    ::operator delete(*slotPtr);  // 0x005c63b3
                *slotPtr = p;
            } else {
                ((UdpLibrary::UdpManager*)p)->ProcessIcmpErrors();   /* 0x0043777e */
                delete p;
            }
        } else {
            ((UdpLibrary::UdpManager*)p)->ProcessIcmpErrors();   /* 0x0043777e */
            delete p;
        }
    } else {
        ((UdpLibrary::UdpManager*)p)->ProcessIcmpErrors();   /* 0x0043777e */
        delete p;
    }
    SetHisReadyTrade(0); // 0x00439f24
}
