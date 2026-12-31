#include "CTradeWnd.h"
#include "Packets.h"   // tradeitem, message 0x40DF
#include "EQ_Item.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
#include "EQPlayer.h"
#include "EQ_Bag.h"
// 0x004e5e25 msg_trade_ieq
// __cdecl, EH-prolog (new EQ_Equipment/Container/Note states 0..4), new-ui vs classic UI paths.

namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy (the real C runtime header)
extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)
#include "EQ_Main.h"
class CEverQuest;
extern "C" char g_0x00806154;   // numbuffer
extern "C" int  g_0x0079541c;   // validation table base

#include "EQMisc.h"


#include "StringTable.h"
    // getString
#include "CEverQuest.h"


void msg_trade_ieq(tradeitem* param)   // 0x004e5e25; message 0x40DF
{
    tradeitem* msg = param;
    char buf[0x200];
    if (msg == 0) return;

    if (g_bNewUI != 0) {
        // NEW UI PATH
        if (g_pTradeTarget == 0) return;
        if (msg->slot < 0) return;
        ((EQ_Item*)msg->item)->EquipSlot = msg->slot;   // the item image's EquipSlot (+0xB8, so +0xBD in the message)
        int action = msg->type;
        switch (action) {
        case 0:
            g_pTradeWnd->AddEquipmentToHisTradeArray((EQ_Equipment*)msg->item);   // 0x00439933
            break;
        case 1:
            g_pTradeWnd->AddContainerToHisTradeArray((EQ_Container*)msg->item);   // 0x00439bcf
            break;
        case 2:
            g_pTradeWnd->AddNoteToHisTradeArray((EQ_Note*)msg->item);   // 0x00439a99
            break;
        case 0xff:
            g_pTradeWnd->DeleteItemFromHisTradeArray((int)*(volatile short*)&msg->slot);   // 0x00439cdc
            break;
        }
        return;
    }

    // CLASSIC UI PATH
    if (g_pEQMain == 0) return;
    if (g_pEQMain->TradeOpen == 0) return;
    if (g_pTradeTarget == 0) return;
    g_pEQMain->TradeAcceptedSelf = 0;
    g_pEQMain->TradeAcceptedOther = 0;
    g_pEQMain->NeedsRedraw = 1;

    short slot = msg->slot;
    if (slot < 0) return;

    EQ_Item* obj;
    if (slot < 8) {
        // MAIN PATH (slot 0..7)
        int s = msg->slot;
        EQ_Container* item = (EQ_Container*)g_pEQMain->TradeTargetItems[s];
        if (item != 0 && item->Type == 1) {
            if (g_pBag1->Active != 0 && (int)item == (int)g_pBag1->Container) {
                item->isOpen = 0;
                g_pBag1->Deactivate();
                g_pBag1->Container = 0;
            } else if (g_pBag2->Active != 0 && (int)item == (int)g_pBag2->Container) {
                item->isOpen = 0;
                g_pBag2->Deactivate();
                g_pBag2->Container = 0;
            }
        }

        int action = msg->type;
        int existing;
        switch (action) {
        case 0:
        {
            // EQUIPMENT state 0
            obj = (EQ_Item*)new EQ_Equipment();
            if (obj == 0) return;
            memcpy((void*)obj, (void*)msg->item, 0x168);  // 0x005c6c50
            if (obj->ID == 0) goto eq_fail;
            if (((EQ_Equipment*)obj)->Skill == 0xd) goto eq_fail2;
            if (((int*)&g_0x0079541c)[obj->IconID] == 0) {
                build_token_string_PARAM((char*)(buf), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa((int)obj->ID, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                g_pEverQuest->dsp_chat(buf, 0xd, 1); // 0x00537f99
                obj->IconID = 0x1f4;
            }
            // merge / place
            {
                int s2 = msg->slot;
                existing = (int)g_pEQMain->TradeTargetItems[s2];
                if (existing != 0 && IsStackable((EQ_Item*)((void*)existing)) != 0) {   // 0x004f0bd4
                    int s3 = msg->slot;
                    EQ_Equipment* ex2 = (EQ_Equipment*)g_pEQMain->TradeTargetItems[s3];
                    if (obj->ID == ex2->ID) goto main_clamp;
                }
                int s4 = msg->slot;
                existing = (int)g_pEQMain->TradeTargetItems[s4];
                ::operator delete((void*)existing);  // 0x005c63b3
                int s5 = msg->slot;
                g_pEQMain->TradeTargetItems[s5] = 0;
                int s6 = msg->slot;
                g_pEQMain->TradeTargetItems[s6] = obj;
                return;
            }
        }
        case 1:
        {
            // CONTAINER state 1
            EQ_Container* c = new EQ_Container();
            obj = (EQ_Item*)c;
            if (obj == 0) return;
            memcpy((void*)obj, (void*)msg->item, 0x114);  // 0x005c6c50
            if (obj->ID == 0) {
                g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0)), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                ((EQ_Container*)obj)->~EQ_Container();
                ::operator delete((void*)obj);  // 0x005c63b3
                return;
            }
            ((EQ_Container*)obj)->isOpen = 0;
            {
                EQ_Item** dp = &((EQ_Container*)obj)->items[0];
                for (int n = 10; n != 0; n--) *dp++ = 0;
            }
            if (((int*)&g_0x0079541c)[obj->IconID] == 0) {
                build_token_string_PARAM((char*)(buf), (int)(STR_BAD_IMAGE_NUMBER_ON_CON), (char*)(_itoa((int)obj->ID, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                g_pEverQuest->dsp_chat(buf, 0xd, 1); // 0x00537f99
                obj->IconID = 0x1f4;
            }
            int s2 = msg->slot;
            existing = (int)g_pEQMain->TradeTargetItems[s2];
            if (existing != 0) {
                ::operator delete((void*)existing);  // 0x005c63b3
                int s3 = msg->slot;
                g_pEQMain->TradeTargetItems[s3] = 0;
            }
            int s4 = msg->slot;
            g_pEQMain->TradeTargetItems[s4] = obj;
            return;
        }
        case 2:
        {
            // NOTE state 2
            EQ_Note* nt = new EQ_Note();
            obj = (EQ_Item*)nt;
            if (obj == 0) return;
            memcpy((void*)obj, (void*)msg->item, 0x108);  // 0x005c6c50
            if (obj->ID == 0) {
                g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0)), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                ((UdpLibrary::UdpManager*)obj)->ProcessIcmpErrors();   /* 0x0043777e */
                ::operator delete((void*)obj);  // 0x005c63b3
                return;
            }
            if (((int*)&g_0x0079541c)[obj->IconID] == 0) {
                build_token_string_PARAM((char*)(buf), (int)(STR_BAD_IMAGE_NUMBER_ON_NOTE), (char*)(_itoa((int)obj->ID, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                g_pEverQuest->dsp_chat(buf, 0xd, 1); // 0x00537f99
                obj->IconID = 0x1f4;
            }
            int s2 = msg->slot;
            existing = (int)g_pEQMain->TradeTargetItems[s2];
            if (existing != 0) {
                ::operator delete((void*)existing);  // 0x005c63b3
                int s3 = msg->slot;
                g_pEQMain->TradeTargetItems[s3] = 0;
            }
            int s4 = msg->slot;
            g_pEQMain->TradeTargetItems[s4] = obj;
            return;
        }
        case 0xff:
        {
            int s2 = msg->slot;
            existing = (int)g_pEQMain->TradeTargetItems[s2];
            if (existing != 0) {
                ::operator delete((void*)existing);  // 0x005c63b3
                int s3 = msg->slot;
                g_pEQMain->TradeTargetItems[s3] = 0;
            }
            break;
        }
        }
        return;
    } else {
        // BAG PATH (slot >= 8)
        if (slot < 0x1e) return;
        short adj = (short)(slot - 0x1e);
        msg->slot = adj;
        int q = adj / 10;
        EQ_Container* bagItem = (EQ_Container*)g_pEQMain->TradeTargetItems[q];
        if (bagItem == 0) return;
        if (bagItem->Type != 1) return;

        int action = msg->type;
        switch (action) {
        case 0:
        {
            // EQUIPMENT state 3
            EQ_Equipment* e = new EQ_Equipment();
            obj = (EQ_Item*)e;
            if (obj == 0) return;
            memcpy((void*)obj, (void*)msg->item, 0x168);  // 0x005c6c50
            if (obj->ID == 0) {
                g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0)), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                ::operator delete((void*)obj);  // 0x005c63b3
                return;
            }
            {
                int sub = (msg->slot) % 10;
                int existing = (int)bagItem->items[sub];
                if (existing != 0 && IsStackable((EQ_Item*)((void*)existing)) != 0) {   // 0x004f0bd4
                    int sub2 = (msg->slot) % 10;
                    EQ_Equipment* ex2 = (EQ_Equipment*)(bagItem->items[sub2]);
                    if (obj->ID == ex2->ID) {
                        unsigned char cnt = ((EQ_Equipment*)obj)->StackCount;
                        unsigned char* pc = &ex2->StackCount;
                        *pc = (unsigned char)(*pc + cnt);
                        if (*pc > 0x14) *pc = 0x14;
                        return;
                    }
                }
                int sub3 = (msg->slot) % 10;
                ::operator delete((void*)(int)bagItem->items[sub3]);  // 0x005c63b3
                int sub4 = (msg->slot) % 10;
                bagItem->items[sub4] = 0;
                int sub5 = (msg->slot) % 10;
                bagItem->items[sub5] = obj;
                return;
            }
        }
        case 2:
        {
            // NOTE state 4
            EQ_Note* nt = new EQ_Note();
            obj = (EQ_Item*)nt;
            if (obj == 0) return;
            memcpy((void*)obj, (void*)msg->item, 0x108);  // 0x005c6c50
            if (obj->ID == 0) {
                g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0)), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                ((UdpLibrary::UdpManager*)obj)->ProcessIcmpErrors();   /* 0x0043777e */
                ::operator delete((void*)obj);  // 0x005c63b3
                return;
            }
            {
                int sub = (msg->slot) % 10;
                int existing = (int)bagItem->items[sub];
                if (existing != 0) {
                    ::operator delete((void*)existing);  // 0x005c63b3
                    int sub2 = (msg->slot) % 10;
                    bagItem->items[sub2] = 0;
                }
                int sub3 = (msg->slot) % 10;
                bagItem->items[sub3] = obj;
                return;
            }
        }
        case 0xff:
        {
            int existing = (int)(bagItem)->items[adj % 10];
            if (existing != 0) {
                ::operator delete((void*)existing);  // 0x005c63b3
                int sub2 = (msg->slot) % 10;
                bagItem->items[sub2] = 0;
            }
            break;
        }
        }
        return;
    }

    if (0) {
    eq_fail2:
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0)), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        ::operator delete((void*)obj);  // 0x005c63b3
        return;
    eq_fail:
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0)), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        ::operator delete((void*)obj);  // 0x005c63b3
        return;
    main_clamp:
        {
            int sC = msg->slot;
            int exC = (int)g_pEQMain->TradeTargetItems[sC];
            unsigned char cnt = ((EQ_Equipment*)obj)->StackCount;
            unsigned char* pc = &((EQ_Equipment*)exC)->StackCount;
            *pc = (unsigned char)(*pc + cnt);
            if (*pc > 0x14) *pc = 0x14;
            return;
        }
    }
}
