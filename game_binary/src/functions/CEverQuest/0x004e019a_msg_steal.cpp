#include "EQ_HSlider2.h"
#include "Packets.h"   // stealMsg, message 0x40AD in and out
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
#include "EQ_PC.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy (the real C runtime header)
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x004e019a msg_steal monster, __cdecl, __EH_prolog (two new-expressions)
// Twin: 0x004dff87 msg_beg (same slider+switch+itoa+build_token_string structure)

class CEverQuest;
extern "C" int  g_0x00806154;    // numbuffer
class EQ_Item;
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQMisc.h"
extern "C" void  __cdecl send_message(int world, int op, void* data, int sz, int relay); // 0x0054e51a; send_message
extern "C" void  __cdecl CheckDupLoreItems(int charInfo);                      // 0x004f13d2; CheckDupLoreItems

#include "CEverQuest.h"

#include "StringTable.h"



void __cdecl msg_steal(unsigned char p1, unsigned char p2, stealMsg* msg)   // 0x004e019a; message 0x40AD
{
    char buffer[256];
    stealMsg pkt;
    EQ_Item* destination;
    EQ_Equipment* e;
    EQ_Note* nt;

    if (msg->status == (char)0xff) {
        msg->status = 0;
        RandNbr();
        pkt.status = 0;
        pkt.money = 0;
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_SOMEONE_IS_TRYING_TO_PICK_YOUR, 0), 0xd, 1); // 0x007f9490; 0x00550efe
        pkt.source = msg->target;   // the reply swaps the two ids
        pkt.target = msg->source;
        if (pkt.status == 5)
            send_message((int)&g_world, OP_PickPocket, &pkt, 0x17a, 1);   // 0x0054e51a
        else
            send_message((int)&g_world, OP_PickPocket, &pkt, 0x12, 1);   // 0x0054e51a
        goto done;
    }

    if (g_WaitingForServerAck > 0)
        g_WaitingForServerAck--;
    else
        g_WaitingForServerAck = 0;

    if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
        g_pHSlider2->Deactivate();
    if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
        g_pHSlider->Cancelled = 1;
        g_pHSlider->Deactivate();
    }

    switch (msg->status) {
    case 0:
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOUR_ATTEMPT_AT_STEALING_WAS_UNSUCCESSFUL, 0), 0x10e, 1); // 0x007f9490; 0x00550efe
        break;
    case 1:
        build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_STOLEN_PLATINUM), (char*)(_itoa(msg->money, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        g_pEverQuest->dsp_chat(buffer, 0x10e, 1); // 0x00537f99
        g_pCharInfo->Platinum += msg->money;
        break;
    case 2:
        build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_STOLEN_GOLD), (char*)(_itoa(msg->money, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        g_pEverQuest->dsp_chat(buffer, 0x10e, 1); // 0x00537f99
        g_pCharInfo->Gold += msg->money;
        break;
    case 3:
        build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_STOLEN_SILVER), (char*)(_itoa(msg->money, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        g_pEverQuest->dsp_chat(buffer, 0x10e, 1); // 0x00537f99
        g_pCharInfo->Silver += msg->money;
        break;
    case 4:
        build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_STOLEN_COPPER), (char*)(_itoa(msg->money, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        g_pEverQuest->dsp_chat(buffer, 0x10e, 1); // 0x00537f99
        g_pCharInfo->Copper += msg->money;
        break;
    case 5:
        {
            char* temp = (char*)::operator new(0xe4);  // 0x005c675d
            g_pReceivedItem = (EQ_Item*)temp;
            if (temp == 0) goto done;
            char* src = msg->data;
            memcpy(temp, src, 0xe4);  // 0x005c6c50
            char savedType = g_pReceivedItem->Type;
            build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_STOLEN_A), g_pReceivedItem->Name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(buffer, 0x10e, 1); // 0x00537f99
            if (g_pReceivedItem->EquipSlot < 0)
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_DROPPED_ITEM, 0), 0x10e, 1); // 0x007f9490; 0x00550efe
            ::operator delete(g_pReceivedItem);  // 0x005c63b3
            g_pReceivedItem = 0;

            if (savedType == 0) {
                e = new EQ_Equipment();
                if (e == 0) goto done;
                memcpy(e, src, 0x168);  // 0x005c6c50
                destination = (EQ_Item*)e;
            } else {
                nt = new EQ_Note();
                if (nt == 0) goto done;
                memcpy(nt, src, 0x108);  // 0x005c6c50
                destination = (EQ_Item*)nt;
            }
            if (destination->EquipSlot >= 0) {
                if (destination->EquipSlot < 0x1e) {
                    if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
                        g_pHSlider2->Deactivate();
                    if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
                        g_pHSlider->Cancelled = 1;
                        g_pHSlider->Deactivate();
                    }
                    if (destination->EquipSlot == 0)
                        g_pDisplay->CursorHasItem = 1;
                    g_pCharInfo->Inventory[(int)destination->EquipSlot] = destination;
                } else {
                    EQ_Item* item = g_pCharInfo->Inventory[(short)(((int)destination->EquipSlot - 0x1e) / 10)];
                    if (item != 0 && item->Type == 1)
                        ((EQ_Container*)item)->items[(short)(((int)destination->EquipSlot - 0x1e) % 10)] = destination;
                }
            }
        }
        break;
    }
    CheckDupLoreItems((int)g_pCharInfo);   // 0x004f13d2
done:;
}
