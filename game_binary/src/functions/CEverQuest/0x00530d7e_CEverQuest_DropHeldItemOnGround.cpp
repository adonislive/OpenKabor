#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // the constants this file now names
#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "EQ_PC.h"
#include "EQPlayer.h"
#include <string.h>  // memcpy (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x00530d7e CEverQuest::DropHeldItemOnGround(int)
// Pattern: __EH_prolog SEH frame, new EQItemList(), send to server, delete
// SEH cookie: 0x5db19a

extern "C" {
    void  __cdecl token_string_to_client_PARAM(int, int, int, int, int, int, int, int, int, int, int, int, int);  // 0x004ef33d; token_string_to_client_PARAM
    void  __cdecl send_message(void*, int, void*, int, int);        // 0x0054e51a
}

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World struct addr
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)


struct EQItemList {
    char  pad_00[8];                  // 0x00..0x07
    short item_id;                    // 0x08..0x09
    char  pad_0a[0x18 - 0x0a];        // 0x0a..0x17
    char  held_slot[10];              // 0x18..0x21 (held item's 10-byte slot data)
    char  slot_data[10][10];          // 0x22..0x85 (10 entries x 10 bytes)
    char  pad_86[2];                  // 0x86..0x87
    int   field_88;                   // 0x88..0x8b
    char  pad_8c[4];                  // 0x8c..0x8f
    float pos_z;                      // 0x90..0x93
    float pos_x;                      // 0x94..0x97
    float pos_y;                      // 0x98..0x9b
    char  name_buf[0xba - 0x9c];      // 0x9c..0xb9 (sprintf buffer)
    short slot_ids[10];               // 0xba..0xcd
    char  pad_ce[6];                  // 0xce..0xd3
    int   field_d4;                   // 0xd4..0xd7
    char  pad_d8[4];                  // 0xd8..0xdb
    int   field_dc;                   // 0xdc..0xdf
    // size = 0xe0
    EQItemList();
    ~EQItemList();
};




#include "CEverQuest.h"
void CEverQuest::DropHeldItemOnGround(int p1)   // 0x00530d7e
{
    if (g_pCharInfo->Inventory[0] != (EQ_Item*)0) {
        EQItemList* itemList = new EQItemList();
        itemList->pos_y = g_pSelf->Y;
        itemList->pos_x = g_pSelf->X;
        itemList->pos_z = g_pSelf->Z;
        short itemID = (g_pCharInfo->Inventory[0])->ID;
        itemList->held_slot[0] = (char)0;
        itemList->item_id = itemID;
        itemList->field_d4 = (int)(g_pCharInfo->Inventory[0])->Weight;
        itemList->field_dc = 0;
        itemList->field_88 = (g_pCharInfo->Inventory[0])->Cost;
        if ((char)(g_pCharInfo->Inventory[0])->Type == 0) {
            memcpy(itemList->held_slot, &((EQ_Equipment*)g_pCharInfo->Inventory[0])->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)  // 0x005c6c50
        }
        sprintf(itemList->name_buf, "%s_ACTORDEF", g_pCharInfo->Inventory[0]->IDFile);  // 0x005c5f6c; 0x00609364
        {
            char* sd = (char*)itemList + 0x22;
            short* sid = (short*)((char*)itemList + 0xba);
            int counter = 10;
            do {
                *sid = -1;
                *sd = (char)0;
                sid = sid + 1;
                sd = sd + 10;
                counter = counter - 1;
            } while (counter != 0);
        }
        EQ_Item* held = g_pCharInfo->Inventory[0];
        if (held->Type == 1) {
        int i = 0;
        if ((unsigned char)((EQ_Container*)held)->Capacity > 0) {
            EQ_Item** containerPtr = ((EQ_Container*)held)->items;
            char* slotData = (char*)itemList + 0x22;
            short* slotID = (short*)((char*)itemList + 0xba);
            do {
                if (*containerPtr != (EQ_Item*)0) {
                    *slotID = (*containerPtr)->ID;
                    itemList->held_slot[0] = (char)0;
                    if ((char)(*containerPtr)->Type == 0) {
                        memcpy(slotData, &((EQ_Equipment*)*containerPtr)->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)  // 0x005c6c50
                    }
                    ::operator delete(*containerPtr);  // 0x005c63b3
                    *containerPtr = (EQ_Item*)0;
                }
                ++i;
                slotID = slotID + 1;
                slotData = slotData + 10;
                ++containerPtr;
            } while (i < (int)((EQ_Container*)held)->Capacity);
        }
        }
        g_pDisplay->CursorHasItem = (char)0;
        if (p1 != 0) {
            token_string_to_client_PARAM(0, STR_YOU_JUST_DROPPED_YOUR, 0xf, (int)g_pCharInfo->Inventory[0], 0, 0, 0, 0, 0, 0, 0, 0, 0);   // 0x004ef33d
        }
        ::operator delete(g_pCharInfo->Inventory[0]);  // 0x005c63b3
        g_pCharInfo->Inventory[0] = (EQ_Item*)0;
        if (passed_solo == 0 && passed_tutorial == 0) {
            send_message(&g_world, OP_GroundSpawn, itemList, 0xe0, 1);   // 0x0054e51a
        }
        if (itemList != (EQItemList*)0) {
            delete itemList;
        }
    }
}
