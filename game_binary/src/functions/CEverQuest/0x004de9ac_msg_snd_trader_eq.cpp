#include "EQ_Item.h"
#include "Packets.h"   // send_eq2, message 0x4217
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
// 0x004de9ac msg_snd_trader_eq
// __cdecl, EH-prolog dispatch on packet type byte (0=Equipment,1=Container,2=Note).
// Twins: 0x004df1f5 msg_send_corpse_notes, 0x004df3ab msg_send_corpse_con.

namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy (the real C runtime header)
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


void msg_snd_trader_eq(int connection, int opcode, send_eq2* msg)   // 0x004de9ac; message 0x4217
{
    if (g_pEQMain == 0) return;
    if (g_pEQMain->MerchantOpen == 0) return;

    char buffer[256];
    EQ_Item* obj;
    short itemId;
    EQ_Equipment* e;
    EQ_Container* c;
    EQ_Note* nt;

    switch (msg->type) {
    case 0: {  // EQUIP -- physically last; holds the canonical common block
        e = new EQ_Equipment();
        if (e == 0) return;
        memcpy(e, msg->item, 0x168);  // 0x005c6c50
        obj = (EQ_Item*)e;
        itemId = e->ID;
        if (itemId == 0) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            ::operator delete(e);  // 0x005c63b3
            goto setflag;
        }
        if (e->Skill == 0xd) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            ::operator delete(e);  // 0x005c63b3
            goto setflag;
        }
common:
        if (g_bNewUI == 0 && (&g_0x0079541c)[obj->IconID] == 0) {
            build_token_string_PARAM((char*)(buffer), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa(itemId, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(buffer, 0xd, 1); // 0x00537f99
            obj->IconID = 0x1f4;
        }
        g_pEQMain->ItemList[msg->location] = obj;
        goto setflag;
    }
    case 1: {  // CONTAINER -- own validation, reload param, own store; holds shared delete
        c = new EQ_Container();
        if (c == 0) return;
        memcpy(c, msg->item, 0x114);  // 0x005c6c50
        obj = (EQ_Item*)c;
        if (c->ID == 0) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            c->~EQ_Container();
del:
            ::operator delete(obj);  // 0x005c63b3
            goto setflag;
        }
        c->isOpen = 0;
        { EQ_Item** dp = &c->items[0]; for (int n = 10; n != 0; n--) *dp++ = 0; }
        if (g_bNewUI == 0 && (&g_0x0079541c)[c->IconID] == 0) {
            build_token_string_PARAM((char*)(buffer), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa(c->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(buffer, 0xd, 1); // 0x00537f99
            c->IconID = 0x1f4;
        }
        g_pEQMain->ItemList[msg->location] = (EQ_Item*)c;
        goto setflag;
    }
    case 2: {  // NOTE -- physically first; jumps forward to common
        nt = new EQ_Note();
        if (nt == 0) return;
        memcpy(nt, msg->item, 0x108);  // 0x005c6c50
        obj = (EQ_Item*)nt;
        itemId = nt->ID;
        if (itemId != 0) goto common;
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
        ((UdpLibrary::UdpManager*)nt)->ProcessIcmpErrors();   /* 0x0043777e */
        goto del;
    }
    }

setflag:
    g_pEQMain->NeedsRedraw = 1;
}
