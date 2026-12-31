// 0x00428317 CMerchantWnd_AddEquipmentToMercArray
// Form M (separate-if).
//   TWO separate `if(cond){error;return;}` -> error body tail-merges into the
//   MIDDLE, store (main body) deferred past RET. Combined `||` (all 11 prior
//   attempts) = Form E -> store inline (+4B near JZ). Twin recipe: 0x004283d8.

#include <string.h>  // memcpy (the real C runtime header)
class CEverQuest;


#include "StringTable.h"

#include "CEverQuest.h"

#include "EQ_Equipment.h"


#include "CMerchantWnd.h"
void CMerchantWnd::AddEquipmentToMercArray(EQ_Equipment* src)   // 0x00428317
{
    char active = (char)Activated;
    if (active == 0) return;

    EQ_Equipment* p = new EQ_Equipment();   // EQ_Equipment ctor 0x004cd7e8
    if (p == 0) return;

    memcpy(p, src, 0x168);  // 0x005c6c50

    if (p->ID == 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        delete p;
        return;
    }
    if (p->Skill == 0xd) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        delete p;
        return;
    }

    short slot = p->EquipSlot;
    if (slot >= 0 && slot <= 0x50) {
        Items[slot] = p;
        return;
    }
    delete p;
}
