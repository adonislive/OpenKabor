#include "EQ_HSlider2.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_HSlider.h"
#include "EqSoundManager.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "CXWnd.h"
#include "EQ_Item.h"
#include "EQ_Equipment.h"
#include "EQ_PC.h"
// 0x004e2df9 msg_snd_ieq
// __cdecl, EH-prolog. new EQ_Equipment(0x168), memcpy from param, slot dispatch.

#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy (the real C runtime header)
#include "EQMisc.h"
extern "C" {
    void  __cdecl CheckDupLoreItems(int);                               // 0x004f13d2; CheckDupLoreItems

    void  __cdecl send_message(int, int, void*, int, int);         // 0x0054e51a; send_message
}

extern "C" unsigned char g_0x008092d8;   // is_new_ui
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World/send target
class EQ_Item;
extern "C" int  g_0x0079541c;   // validation table base
extern "C" int  g_0x00806154;   // itoa scratch buffer


#include "StringTable.h"

#include "CEverQuest.h"
#include "Packets.h"   // eq_exception, message 0x4148 out



void __cdecl msg_snd_ieq(void* param)   // 0x004e2df9
{
    EQ_Equipment* e = new EQ_Equipment();
    if (e == 0) return;
    memcpy(e, param, 0x168);  // 0x005c6c50

    eq_exception errorPacket;   // message 0x4148: the reply when the server's item can't be placed (msg = the reason)
    char buffer[512];

    if (e->Skill == 0xd || e->ID < 1) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
        ::operator delete(e);  // 0x005c63b3
        errorPacket.oldNum = 0xfffffffe; errorPacket.newNum = 0xfffffffe; errorPacket.msg = 0x12;
        send_message((int)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
        return;
    }

    if (g_bNewUI == 0
        && g_pEverQuest->GameState == 5
        && (&g_0x0079541c)[e->IconID] == 0) {
        build_token_string_PARAM((char*)(buffer), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa(e->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
        g_pEverQuest->dsp_chat(buffer, 0xd, 1); // 0x00537f99
        e->IconID = 0x1f4;
    }

    if (e->EffectBuffType != 0) {
        g_pReceivedItem = (EQ_Item*)(int)e;
        if (IsStackable(e) != 0 && e->StackCount <= 0) {   // 0x004f0bd4
            build_token_string_PARAM((char*)(buffer), (int)(STR_BAD_CHARGES_ON_STACKABLE_DELETING), (char*)(_itoa(e->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(buffer, 0xd, 1); // 0x00537f99
            ::operator delete(e);  // 0x005c63b3
            errorPacket.oldNum = 0xfffffffe; errorPacket.newNum = 0xfffffffe; errorPacket.msg = 0x13;
            send_message((int)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
            return;
        }
    }

    {
        EQ_HSlider2* hs2 = g_pHSlider2;
        if (hs2 != 0 && hs2->Active != 0)
            hs2->Deactivate();
        EQ_HSlider* hs = g_pHSlider;
        if (hs != 0 && hs->Active != 0) {
            hs->Cancelled = 1;
            g_pHSlider->Deactivate();
        }
    }

    {
        short slot = e->EquipSlot;
        if (slot < 0x1e) {
            g_pCharInfo->Inventory[slot] = (EQ_Item*)e;
            if (e->EquipSlot > 0) {
                if (e->EquipSlot < 0x15)
                    g_pEverQuest->UpdateMyAppearance(); // 0x0053dabf
                g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
            }
        } else if (slot <= 0x154) {
            int q = (slot - 0x1e) / 10;
            int rem = (slot - 0x1e) % 10;
            if (q == 0x1e) q = 0;
            EQ_Container* cont = (EQ_Container*)(g_pCharInfo->Inventory[q]);
            if (cont == 0 || cont->Type != 1) {
                ::operator delete(e);  // 0x005c63b3
                errorPacket.oldNum = 0xfffffffe; errorPacket.newNum = 0xfffffffe; errorPacket.msg = 0x14;
                send_message((int)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
                return;
            }
            if (g_pCharInfo->Inventory[q] != 0) {
                cont->items[rem] = e;
                g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
            } else {
                ::operator delete(e);  // 0x005c63b3
                errorPacket.oldNum = 0xfffffffe; errorPacket.newNum = 0xfffffffe; errorPacket.msg = 0x15;
                send_message((int)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
                return;
            }
        } else if (slot >= 0x7d0 && slot < 0x7d9) {
            g_pCharInfo->InventoryBankItem[slot - 2000] = (EQ_Item*)e;
            goto finalize;
        } else if (slot >= 0x7ee) {
            int base = slot - 0x7d0;
            int q = (base - 0x1e) / 10;
            EQ_Item* bankC = g_pCharInfo->InventoryBankItem[q];
            if (bankC == 0 || bankC->Type != 1) {
                ::operator delete(e);  // 0x005c63b3
                errorPacket.oldNum = 0xfffffffe; errorPacket.newNum = 0xfffffffe; errorPacket.msg = 0x16;
                send_message((int)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
                return;
            }
            if ((int)g_pCharInfo->InventoryBankItem[q] != 0) {
                ((EQ_Container*)bankC)->items[(base - 0x1e) % 10] = (EQ_Item*)e;
                goto finalize;
            }
            ::operator delete(e);  // 0x005c63b3
            errorPacket.oldNum = 0xfffffffe; errorPacket.newNum = 0xfffffffe; errorPacket.msg = 0x17;
            send_message((int)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
            return;
        } else {
            ::operator delete(e);  // 0x005c63b3
            errorPacket.oldNum = 0xfffffffe; errorPacket.newNum = 0xfffffffe; errorPacket.msg = 0x18;
            send_message((int)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
            return;
        }
    }

finalize:
    CheckDupLoreItems((int)g_pCharInfo);   // 0x004f13d2
    UpdateLight(g_pCharInfo);
    if (g_pCharInfo->Inventory[0] != 0)
        g_pDisplay->CursorHasItem = 1;
    return;
}
