#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy (the real C runtime header)
#include "CLootWnd.h"
// 0x004df03d msg_send_corpse_eq
// Mac (__Z18msg_send_corpse_eqP12EQ_Equipment) and PPC (msg_send_corpse_eq__FP12EQ_Equipment) name it as our code does; the file
// name and the label were msg_send_corpse_eq_equip.
// __cdecl, EH-prolog new EQ_Equipment() + conditional delete, EQ_Main slot arrays + sub-containers.
// Twin: 0x004df1f5 msg_send_corpse_notes (sibling, byte-validated).

extern "C" {
}

extern "C" unsigned char g_0x008092d8;   // is_new_ui
#include "EQ_Main.h"
class CEverQuest;
extern "C" int  g_0x00806154;   // itoa scratch buffer
extern "C" int  g_0x0079541c;   // validation table base


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


void msg_send_corpse_eq(EQ_Equipment* param)   // 0x004df03d
{
    int slot = 0;

    if (g_bNewUI) {
        g_pLootWnd->AddEquipmentToLootArray(param); // 0x004267b8
        return;
    }

    if (g_pEQMain == 0) return;
    g_pEQMain->NeedsRedraw = 1;

    EQ_Equipment* equip = new EQ_Equipment();
    if (equip == 0) return;

    memcpy(equip, param, 0x168);  // 0x005c6c50

    if (equip->ID == 0)
        goto do_string;

    if (equip->Skill == 0xd) {
do_string:
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
        ::operator delete(equip);  // 0x005c63b3
    } else {
        if ((&g_0x0079541c)[equip->IconID] == 0) {
            char buffer[512];
            build_token_string_PARAM((char*)(buffer), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa(equip->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(buffer, 0xd, 1); // 0x00537f99
            equip->IconID = 0x1f4;
        }

        while (g_pEQMain->LootSlots[slot] != -1) {
            slot++;
            if (slot >= 0x1e) break;
        }

        short b8 = equip->EquipSlot;
        if (b8 < 0x1e) {
            g_pEQMain->LootSlots[slot] = b8;
            g_pEQMain->ItemList[slot] = (EQ_Item*)equip;
            return;
        }
        if (b8 >= 0x190) return;

        int v = (short)(b8 - 0x1e);
        short q = v / 10;
        short r = v % 10;

        int j = 0;
        short* p2 = g_pEQMain->LootSlots;   // on purpose a pointer walk: as LootSlots[j] the function's size changes (0 of 4, measured)
        while (*p2 != q) {
            j++;
            p2++;
            if (j >= 0x1e) break;
        }

        EQ_Container* container = (EQ_Container*)g_pEQMain->ItemList[j];
        if (container != 0) {
            container->items[r] = (EQ_Item*)equip;
        }
    }
}
