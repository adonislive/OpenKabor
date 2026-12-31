#include "EQ_Item.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy (the real C runtime header)
extern int g_0x0074af80; // decompress dest buffer
#include "CMerchantWnd.h"
// 0x004dec8f msg_snd_merchant_eq  -- __cdecl(int connection, int opcode, fileList* msg, int length)
// Adapted from solved twin 0x004de9ac msg_snd_trader_eq (same class/pattern).
// EH-prolog new-expr cleanup; switch type 0=Equip(state0)/1=Container(1)/2=Note(2).

extern "C" {
    int   __cdecl DecompressBuffer(void*, void*, int, int);            // 0x004dbc8c; DecompressBuffer
}

extern "C" unsigned char g_0x008092d8;   // is_new_ui
#include "EQ_Main.h"
class CEverQuest;
extern "C" int  g_0x00806154;   // itoa scratch buffer
extern "C" int  g_0x0079541c;   // validation table base


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // fileList, itemRecord: message 0x400C; after the other includes on purpose (measured): with argumentText added to Packets.h, this function's code changes (same size, 10 bytes at +0x36b) unless Packets.h comes last


void msg_snd_merchant_eq(int connection, int opcode, fileList* msg, int length)   // 0x004dec8f; message 0x400C
{
    unsigned int decSize = (unsigned int)DecompressBuffer(msg->compressed, &g_0x0074af80,   // 0x004dbc8c
                                                       length - 2, 0x7120);
    if (decSize != (unsigned int)(msg->count * 0x16a))
        msg->count = (short)(decSize / 0x16a);

    int i = 0;
    if (msg->count > 0) {
        itemRecord* rec = (itemRecord*)&g_0x0074af80;   // the decompressed itemRecords
        do {
            if (g_bNewUI != 0) {
                switch (rec->type) {
                case 0: g_pMerchantWnd->AddEquipmentToMercArray((EQ_Equipment*)rec->item); break; // 0x00428317
                case 1: g_pMerchantWnd->AddContainerToMercArray((EQ_Container*)rec->item); break; // 0x0042849d
                case 2: g_pMerchantWnd->AddNoteToMercArray((EQ_Note*)rec->item); break; // 0x004283d8
                }
            } else {
                if (g_pEQMain == 0) return;
                if (g_pEQMain->MerchantOpen == 0) return;

                char buffer[512];
                EQ_Item* obj;
                short itemId;
                EQ_Equipment* e;
                EQ_Container* c;
                EQ_Note* nt;

                switch (rec->type) {
                case 0: {  // EQUIP -- physically last; holds the canonical common block
                    e = new EQ_Equipment();
                    if (e == 0) return;
                    memcpy(e, rec->item, 0x168);  // 0x005c6c50
                    obj = (EQ_Item*)e;
                    itemId = e->ID;
                    if (itemId == 0) {
                        g_pEverQuest->dsp_chat( // 0x00537f99
                            g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                        ::operator delete(obj);  // 0x005c63b3
                        goto setflag;
                    }
                    if (e->Skill == 0xd) {
                        g_pEverQuest->dsp_chat( // 0x00537f99
                            g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                        ::operator delete(obj);  // 0x005c63b3
                        goto setflag;
                    }
                    if (e->EquipSlot > 0x1d) { ::operator delete(obj); goto setflag; }  // 0x005c63b3
                    if (g_bNewUI == 0 && (&g_0x0079541c)[obj->IconID] == 0) {
                        build_token_string_PARAM((char*)(buffer), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa(itemId, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                        g_pEverQuest->dsp_chat(buffer, 0xd, 1); // 0x00537f99
                        obj->IconID = 0x1f4;
                    }
                    g_pEQMain->ItemList[obj->EquipSlot] = obj;
                    goto setflag;
                }
                case 1: {  // CONTAINER -- own token block, own store
                    c = new EQ_Container();
                    if (c == 0) return;
                    memcpy(c, rec->item, 0x114);  // 0x005c6c50
                    obj = (EQ_Item*)c;
                    if (c->ID == 0) {
                        g_pEverQuest->dsp_chat( // 0x00537f99
                            g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                        c->~EQ_Container();
                        ::operator delete(obj);  // 0x005c63b3
                        goto setflag;
                    }
                    if (c->EquipSlot > 0x1d) { c->~EQ_Container(); ::operator delete(obj); goto setflag; }  // 0x005c63b3
                    c->isOpen = 0;
                    { EQ_Item** dp = &c->items[0]; for (int n = 10; n != 0; n--) *dp++ = 0; }
                    if (g_bNewUI == 0 && (&g_0x0079541c)[c->IconID] == 0) {
                        build_token_string_PARAM((char*)(buffer), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa(c->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                        g_pEverQuest->dsp_chat(buffer, 0xd, 1); // 0x00537f99
                        c->IconID = 0x1f4;
                    }
                    g_pEQMain->ItemList[c->EquipSlot] = (EQ_Item*)c;
                    goto setflag;
                }
                case 2: {  // NOTE -- physically first; jumps forward to common
                    nt = new EQ_Note();
                    if (nt == 0) return;
                    memcpy(nt, rec->item, 0x108);  // 0x005c6c50
                    obj = (EQ_Item*)nt;
                    itemId = nt->ID;
                    if (itemId == 0) {
                        g_pEverQuest->dsp_chat( // 0x00537f99
                            g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                        ((UdpLibrary::UdpManager*)nt)->ProcessIcmpErrors();   /* 0x0043777e */
                        ::operator delete(obj);  // 0x005c63b3
                        goto setflag;
                    }
                    if (nt->EquipSlot > 0x1d) {
                        ((UdpLibrary::UdpManager*)nt)->ProcessIcmpErrors();   /* 0x0043777e */
                        ::operator delete(obj);  // 0x005c63b3
                        goto setflag;
                    }
                    if (g_bNewUI == 0 && (&g_0x0079541c)[nt->IconID] == 0) {
                        build_token_string_PARAM((char*)(buffer), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa(itemId, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                        g_pEverQuest->dsp_chat(buffer, 0xd, 1); // 0x00537f99
                        nt->IconID = 0x1f4;
                    }
                    g_pEQMain->ItemList[nt->EquipSlot] = (EQ_Item*)nt;
                    goto setflag;
                }
                }
                goto setflag;
setflag:
                g_pEQMain->NeedsRedraw = 1;
            }
            i++;
            rec++;
        } while (i < msg->count);
    }
}
