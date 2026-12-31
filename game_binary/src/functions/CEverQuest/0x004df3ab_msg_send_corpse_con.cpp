#include "EQ_Container.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy (the real C runtime header)
#include "CLootWnd.h"
// 0x004df3ab msg_send_corpse_con
// __cdecl, EH-prolog new EQ_Container() + conditional delete, EQ_Main slot arrays.
// Twin: 0x00426a15 CLootWnd::AddContainerToLootArray (new-ui sibling, byte-validated).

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


void msg_send_corpse_con(void* param)   // 0x004df3ab
{
    int slot = 0;

    if (g_bNewUI) {
        g_pLootWnd->AddContainerToLootArray((EQ_Container*)param); // 0x00426a15
        return;
    }

    if (g_pEQMain == 0) return;
    g_pEQMain->NeedsRedraw = 1;

    EQ_Container* obj = new EQ_Container();
    if (obj == 0) return;

    memcpy(obj, param, 0x114);  // 0x005c6c50

    if (obj->ID == 0) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
        delete obj;
        return;
    }

    obj->isOpen = 0;
    EQ_Item** dp = &obj->items[0];
    for (int n = 10; n != 0; n--) *dp++ = 0;

    if ((&g_0x0079541c)[obj->IconID] == 0) {
        char buffer[512];
        build_token_string_PARAM((char*)(buffer), (int)(STR_BAD_IMAGE_NUMBER_ON_CON), (char*)(_itoa(obj->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
        g_pEverQuest->dsp_chat(buffer, 0xd, 1); // 0x00537f99
        obj->IconID = 0x1f4;
    }

    obj->isOpen = 0;

    while (g_pEQMain->LootSlots[slot] != -1) {
        slot++;
        if (slot >= 0x1e) break;
    }
    g_pEQMain->LootSlots[slot] = obj->EquipSlot;
    g_pEQMain->ItemList[slot] = (EQ_Item*)obj;
}
