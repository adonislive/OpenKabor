#include "EQ_Note.h"
// 0x004283d8 CMerchantWnd::AddNoteToMercArray (197 bytes)
// Matching twin 0x00439a99 exactly: p=0 first, src==p, p==0, explicit dtor

namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <string.h>  // memcpy (the real C runtime header)
class CEverQuest;


#include "StringTable.h"

#include "CEverQuest.h"



#include "CMerchantWnd.h"
void CMerchantWnd::AddNoteToMercArray(EQ_Note* src)   // 0x004283d8
{
    char active = (char)Activated;
    if (active == 0) return;

    EQ_Note* p = (EQ_Note*)0;
    if (src == p) return;

    p = new EQ_Note();
    if (p == 0) return;

    memcpy(p, src, 0x108);  // 0x005c6c50

    if (p->ID == 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        ((UdpLibrary::UdpManager*)p)->ProcessIcmpErrors();   /* 0x0043777e */
        delete p;
        return;
    }

    short slot = p->EquipSlot;
    if (slot >= 0 && slot <= 0x50) {
        Items[slot] = p;
        return;
    }
    ((UdpLibrary::UdpManager*)p)->ProcessIcmpErrors();   /* 0x0043777e */
    delete p;
}
