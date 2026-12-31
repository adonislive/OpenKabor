#include "EQ_HSlider2.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Item.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_PC.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy (the real C runtime header)
extern int g_0x00798690; // g_movementSpeedModifier
extern int g_0x00799730; // weather_received
// 0x004e10bf CEverQuest_msgStartIeq
// MMOBUGS's list, Mac (__ZN10CEverQuest11msgStartIeqEPv) and PPC (msgStartIeq__10CEverQuestFPv) name it as our code does. The
// file had no label line and was named msg_snd_ieq, the name of msg_snd_ieq 0x004e2df9 (its old test note said so too).
// Modeled on byte-exact twin 0x004e0a6d CEverQuest_msgStartIcon (same class/idiom):
//   eq_exception errorPacket message (0x4148), ::operator delete (deferred cleanup), inline sends, result var.
// thiscall member (this=ECX, field 0x5ac), one stack param = packet, RET 4.

#include "EQMisc.h"
extern "C" {
    void  __cdecl CheckDupLoreItems(int);                               // 0x004f13d2; CheckDupLoreItems

    void  __cdecl send_message(void*, int, void*, int, int);        // 0x0054e51a; send_message/OpCode
}

extern "C" unsigned char g_0x008092d8;  // is_new_ui
extern "C" int  g_0x0079541c;  // validation table base
extern "C" int  g_0x00806154;  // itoa scratch buffer
class CEverQuest;
class EQ_Item;
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "StringTable.h"

#include "CEverQuest.h"
#include "Packets.h"   // eq_exception, message 0x4148 out



int CEverQuest::msgStartIeq(void* packet)   // 0x004e10bf
{
    EQ_Equipment* item = new EQ_Equipment();
    memcpy(item, packet, 0x168);  // 0x005c6c50

    eq_exception errorPacket;   // message 0x4148: the reply when the server's item can't be placed (msg = the reason)
    char tokenbuf[512];
    int result;
    short slot;
    EQ_Item** slotPtr;

    if (g_0x00799730 == 0 && g_0x00798690 == 0) {
        if (item->Skill == 0xd || item->ID < 1) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            ::operator delete(item);
            errorPacket.oldNum = 0xfffffffe;
            errorPacket.newNum = 0xfffffffe;
            errorPacket.msg = 1;
            send_message(&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
            return 0;
        }

        if (g_bNewUI == 0 && GameState == 5 &&
            (&g_0x0079541c)[item->IconID] == 0) {
            build_token_string_PARAM((char*)(tokenbuf), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa(item->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(tokenbuf, 0xd, 1); // 0x00537f99
            item->IconID = 0x1f4;
        }

        if (item->EffectBuffType != 0) {
            g_pReceivedItem = (EQ_Item*)(int)item;
            if (IsStackable(item) != 0) {   // 0x004f0bd4
                if (item->StackCount > 0) goto place;
                build_token_string_PARAM((char*)(tokenbuf), (int)(STR_BAD_CHARGES_ON_STACKABLE_DELETING), (char*)(_itoa(item->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                g_pEverQuest->dsp_chat(tokenbuf, 0xd, 1); // 0x00537f99
                ::operator delete(item);
                errorPacket.oldNum = 0xfffffffe;
                errorPacket.newNum = 0xfffffffe;
                errorPacket.msg = 2;
                send_message(&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
                return 0;
            }
        }

place:
        if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
            g_pHSlider2->Deactivate();
        result = 1;
        if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
            g_pHSlider->Cancelled = 1;
            g_pHSlider->Deactivate();
        }

        slot = item->EquipSlot;
        if (slot < 0x1e) {
            g_pCharInfo->Inventory[slot] = (EQ_Item*)item;
            goto assign;
        }
        if (slot <= 0x154) {
            short idx = (short)((slot - 0x1e) / 10);
            short sub = (slot - 0x1e) % 10;
            if (idx == 0x1e) idx = 0;
            EQ_Container* cont = (EQ_Container*)(g_pCharInfo->Inventory[idx]);
            if (cont == 0 || cont->Type != 1) {
                ::operator delete(item);
                errorPacket.oldNum = 0xfffffffe;
                errorPacket.newNum = 0xfffffffe;
                errorPacket.msg = 3;
                send_message(&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), result);   // 0x0054e51a
                return 0;
            }
            cont = (EQ_Container*)(g_pCharInfo->Inventory[idx]);
            if (cont == 0 || (int)cont->items[sub] != 0) {
                ::operator delete(item);
                errorPacket.oldNum = 0xfffffffe;
                errorPacket.newNum = 0xfffffffe;
                errorPacket.msg = 4;
                send_message(&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), result);   // 0x0054e51a
                return 0;
            }
            slotPtr = &cont->items[sub];
            goto dostore;
        }
        if (slot >= 0x7d0 && slot < 0x7d9) {
            g_pCharInfo->InventoryBankItem[(short)(slot - 0x7d0)] = (EQ_Item*)item;
            goto assign;
        }
        if (slot >= 0x7ee) {
            short idx = (short)(((short)(slot - 0x7d0) - 0x1e) / 10);
            short sub = ((short)(slot - 0x7d0) - 0x1e) % 10;
            EQ_Container* cont = (EQ_Container*)(g_pCharInfo->InventoryBankItem[idx]);
            if (cont == 0 || cont->Type != 1) {
                ::operator delete(item);
                errorPacket.oldNum = 0xfffffffe;
                errorPacket.newNum = 0xfffffffe;
                errorPacket.msg = 5;
                send_message(&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), result);   // 0x0054e51a
                return 0;
            }
            cont = (EQ_Container*)(g_pCharInfo->InventoryBankItem[idx]);
            if (cont == 0 || (int)cont->items[sub] != 0) {
                ::operator delete(item);
                errorPacket.oldNum = 0xfffffffe;
                errorPacket.newNum = 0xfffffffe;
                errorPacket.msg = 6;
                send_message(&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), result);   // 0x0054e51a
                return 0;
            }
            slotPtr = &cont->items[sub];
            goto dostore;
        }
        ::operator delete(item);
        errorPacket.oldNum = 0xfffffffe;
        errorPacket.newNum = 0xfffffffe;
        errorPacket.msg = 7;
        send_message(&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), result);   // 0x0054e51a
        return 0;

dostore:
        *(int*)slotPtr = (int)item;
assign:
        CheckDupLoreItems((int)g_pCharInfo);   // 0x004f13d2
        UpdateLight(g_pCharInfo);
        if (g_pCharInfo->Inventory[0] != 0)
            g_pDisplay->CursorHasItem = 1;
        return result;
    } else {
        errorPacket.msg = 1000;
        errorPacket.oldNum = 0xfffffffe;
        errorPacket.newNum = 0xfffffffe;
        if (g_0x00798690 != 0)
            errorPacket.msg = 2000;
        send_message(&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
    }
    return 0;
}
