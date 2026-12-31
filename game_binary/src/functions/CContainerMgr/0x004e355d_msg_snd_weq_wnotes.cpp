#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
#include "EQ_PC.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy (the real C runtime header)
#include "CContainerMgr.h"
// 0x004e355d msg_snd_weq_wnotes

extern "C" {
}

extern "C" unsigned char g_0x008092d8;   // is_new_ui
#include "EQ_Main.h"
class CContainerMgr;
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
class CEverQuest;
extern "C" int  g_0x00806154;   // itoa scratch buffer
extern "C" int  g_0x0079541c;   // validation table base


#include "StringTable.h"

#include "CEverQuest.h"





#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void msg_snd_weq_wnotes(int itemData, int itemType)   // 0x004e355d
{
    char buffer1[0x200];   // equip token buffer  (EBP-0x20c)
    char buffer2[0x200];   // note  token buffer  (EBP-0x40c)
    EQ_Item* obj;

    if (0) {
    L_print_del:
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
    L_del:                          // shared loser copy of the delete tail
        ::operator delete(obj);  // 0x005c63b3
        return;
    L_del2:                         // 2nd copy: merges back (0 bytes) but makes the two
        ::operator delete(obj);  // 0x005c63b3; note print bodies IL-DISTINCT (different goto target)
        return;
    }

    if (g_bNewUI != 0) {
        // ========== NEW UI ==========
        EQ_Equipment* e;
        EQ_Note*      nt;
        short         slot;

        if (itemType == 0) {
            e = new EQ_Equipment();                   // EH state 0
            if (e == 0) return;
            memcpy(e, (void*)itemData, 0x168);  // 0x005c6c50
            if (e->ID == 0) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                ::operator delete(e);  // 0x005c63b3
                return;
            }
            if (e->Skill == 0xd) { obj = e; goto L_print_del; }
            slot = e->EquipSlot;                             // LAST-created feeder -> owns the tail
            if (slot >= 0 && slot < 10)
                g_pContainerMgr->SetWorldContainerItem(e, slot); // 0x0063d6b8; 0x0041682c
            return;
        }
        if (itemType == 2) {
            nt = new EQ_Note();                       // EH state 1
            if (nt == 0) return;
            memcpy(nt, (void*)itemData, 0x108);  // 0x005c6c50
            if (nt->ID == 0) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                ((UdpLibrary::UdpManager*)nt)->ProcessIcmpErrors();   /* 0x0043777e */
                obj = nt;
                goto L_del;
            }
            slot = nt->EquipSlot;                        // loser copy: exits via goto, not return
            if (slot >= 0 && slot < 10)
                g_pContainerMgr->SetWorldContainerItem(nt, slot); // 0x0063d6b8; 0x0041682c
            goto L_end;
        }
        return;
    }

    // ========== CLASSIC UI ==========
    if (g_pEQMain == 0) return;
    if (g_pEQMain->WorldContainer == 0) return;

    if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
        g_pHSlider2->Deactivate();

    if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
        g_pHSlider->Cancelled = 1;
        g_pHSlider->Deactivate();
    }

    if (itemType == 0) {
        EQ_Equipment* e = new EQ_Equipment();         // EH state 2
        if (e == 0) return;
        memcpy(e, (void*)itemData, 0x168);  // 0x005c6c50
        if (e->ID == 0) {
            obj = e; goto L_print_del;
        }
        if (e->Skill == 0xd) {
            obj = e; goto L_print_del;
        }
        if ((&g_0x0079541c)[e->IconID] == 0) {
            build_token_string_PARAM((char*)(buffer1), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa(e->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(buffer1, 0xd, 1); // 0x00537f99
            e->IconID = 0x1f4;
        }
        short slot = e->EquipSlot;
        if (slot >= 0 && slot < 10) {
            EQ_Container* container = g_pEQMain->WorldContainer;
            if (container != 0 && slot < (short)(unsigned char)container->Capacity)
                container->items[slot] = e;
        }
    } else if (itemType == 2) {
        EQ_Note* nt = new EQ_Note();                  // EH state 3
        if (nt == 0) return;
        memcpy(nt, (void*)itemData, 0x108);  // 0x005c6c50
        if (nt->ID == 0) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            ((UdpLibrary::UdpManager*)nt)->ProcessIcmpErrors();   /* 0x0043777e */
            obj = nt;
            goto L_del2;
        }
        if ((&g_0x0079541c)[nt->IconID] == 0) {
            build_token_string_PARAM((char*)(buffer2), (int)(STR_BAD_IMAGE_NUMBER_ON_NOTE), (char*)(_itoa(nt->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(buffer2, 0xd, 1); // 0x00537f99
            nt->IconID = 0x1f4;
        }
        short slot = nt->EquipSlot;
        if (slot >= 0 && slot < 10) {
            EQ_Container* container = g_pEQMain->WorldContainer;
            if (container != 0 && slot < (short)(unsigned char)container->Capacity)
                container->items[slot] = nt;
        }
    }

    if (g_pCharInfo->Inventory[0] != 0)
        g_pDisplay->CursorHasItem = 1;
    else
        g_pDisplay->CursorHasItem = 0;
L_end: ;
}
