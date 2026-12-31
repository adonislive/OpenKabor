#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_Note.h"
// 0x004268e3 CLootWnd_AddNoteToLootArray
// Mac (__ZN8CLootWnd18AddNoteToLootArrayEP7EQ_Note), PPC (AddNoteToLootArray__8CLootWndFP7EQ_Note) and MMOBUGS's list
// (EQClasses.h:2788, (EQ_Item*)); ours: processLootNotes. While the window is open it copies a note (0x108 bytes) into the
// first free loot slot, or into its bag. Callers: msg_send_corpse_notes 0x004df1f5, HandleWorldMessage 0x004e829f.
// the solved twin 0x004267b8's widening web `int slotId = d;`
// (twin header: "the widening web that suppresses the this+0x138 rebase")

namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <string.h>  // memcpy (the real C runtime header)

class CEverQuest;


#include "StringTable.h"


#include "CEverQuest.h"



#include "CLootWnd.h"
void CLootWnd::AddNoteToLootArray(EQ_Note* incoming)   // 0x004268e3
{
    char active = Activated;
    if (active == 0) return;

    if (incoming == 0) return;

    EQ_Note* newNote = new EQ_Note();
    if (newNote == 0) return;

    memcpy(newNote, incoming, 0x108);  // 0x005c6c50

    if (newNote->ID == 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        ((UdpLibrary::UdpManager*)newNote)->ProcessIcmpErrors();   /* 0x0043777e */
        delete newNote;
        return;
    }

    int i = 0;
    for (; i < 0x1e; i++) {
        if (ItemSlotIndex[i] == -1) break;
    }

    short idx = newNote->EquipSlot;
    if (idx < 0x1e) {
        ItemSlotIndex[i] = idx;
        Item[i] = newNote;
    } else if (idx < 0x190) {
        short d  = idx - 0x1e;
        int   slotId = d;
        short q  = slotId / 10;
        short r  = slotId % 10;
        for (int j = 0; j < 0x1e; j++) {
            if (ItemSlotIndex[j] == q) {
                EQ_Container* bag = (EQ_Container*)Item[j];
                if (bag) {
                    bag->items[r] = newNote;
                }
                break;
            }
        }
    }
}
