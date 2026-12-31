#include "EQ_Container.h"
// RD4: BREAKS ASSUMPTION "the widening web that suppresses the this+0x138
// rebase must be `int qi = q` (on the compare operand)."
// T13 buys the suppression with a widening web on q -- and that is exactly why
// its idiv parks the REMAINDER (q gets materialised fresh from the 2nd idiv).
// Put the widening on `d` instead: the original ALREADY widens d (`movsx ecx,ax`
// before the first idiv), so `int slotId = d;` is byte-natural, supplies the same
// kind of extra web, and leaves q/r untouched so the park stays QUOTIENT.

#include <string.h>  // memcpy (the real C runtime header)

class CEverQuest;


#include "StringTable.h"

#include "CEverQuest.h"

#include "EQ_Equipment.h"


#include "CLootWnd.h"
void CLootWnd::AddEquipmentToLootArray(EQ_Equipment* src)   // 0x004267b8
{
    char isActive = Activated;
    if (isActive == 0) return;

    EQ_Equipment* obj = new EQ_Equipment();   // EQ_Equipment ctor 0x004cd7e8
    if (obj == 0) return;

    memcpy(obj, src, 0x168);  // 0x005c6c50

    if (obj->ID == 0)
        goto do_error;
    if (obj->Skill == 0xd) {
do_error:
        {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
            delete obj;
        }
        return;
    }

    int i = 0;
    for (; i < 0x1e; i++) {
        if (ItemSlotIndex[i] == -1) break;
    }

    short slot = obj->EquipSlot;
    if (slot < 0x1e) {
        ItemSlotIndex[i] = slot;
        Item[i] = obj;
    } else if (slot < 0x190) {
        short d = slot - 0x1e;
        int   slotId = d;
        short q = slotId / 10;
        short r = slotId % 10;
        for (int j = 0; j < 0x1e; j++) {
            if (ItemSlotIndex[j] == q) {
                EQ_Container* bag = (EQ_Container*)Item[j];
                if (bag) {
                    bag->items[r] = obj;
                }
                break;
            }
        }
    }
}
