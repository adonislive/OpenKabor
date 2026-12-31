#include "EQ_HSlider2.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_Note.h"
#include "EQ_PC.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
extern int g_0x00798690; // g_movementSpeedModifier
extern int g_0x00799730; // weather_received
// 0x004e0d29 CEverQuest_msgStartInotes
// Twin: 0x004e0a6d CEverQuest_msgStartIcon (same class sibling msg handler)

class CEverQuest;
extern "C" unsigned char g_0x008092d8;  // is_new_ui (byte)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int g_0x0079541c;  // globalItemValidationTable
extern "C" int g_0x00806154;  // numbuffer

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);  // 0x005c6c50 _memcpy (the library_names.h prototype)
extern "C" char* __cdecl _itoa(int, char*, int);  // 0x005d65ab __itoa (the library_names.h prototype)
extern "C" void CheckDupLoreItems(void* charInfo);                      // 0x004f13d2
extern "C" void send_message(void* world, int op, void* buf, int len, int flag);  // send_message 0x0054e51a: the definer's C name

#include "StringTable.h"
#include "CEverQuest.h"



#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // eq_exception, message 0x4148 out
int CEverQuest::msgStartInotes(void* msg)   // 0x004e0d29
{
    eq_exception errorPacket;   // message 0x4148: the reply when the server's note can't be placed (msg = the reason)
    char tokbuf[512];
    short slot;
    EQ_Item** slotPtr;
    EQ_Container* container;
    short containerIndex;
    short slotIndex;

    EQ_Note* note = new EQ_Note;
    if (note == 0)
        return 0;
    memcpy(note, msg, 0x108);  // 0x005c6c50
    if (g_0x00799730 == 0 && g_0x00798690 == 0) {
        if (note->ID == 0) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
            ((UdpLibrary::UdpManager*)note)->ProcessIcmpErrors();   /* 0x0043777e */
            ::operator delete(note);
            errorPacket.oldNum = 0xfffffffe;
            errorPacket.newNum = 0xfffffffe;
            errorPacket.msg = 8;
            send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
            return 0;
        }
        if (g_bNewUI == 0 && GameState == 5 &&
            (&g_0x0079541c)[note->IconID] == 0) {
            build_token_string_PARAM((char*)(tokbuf), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa((int)note->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
            g_pEverQuest->dsp_chat(tokbuf, 0xd, 1); // 0x00537f99
            note->IconID = 500;
        }
        if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
            g_pHSlider2->Deactivate();
        if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
            g_pHSlider->Cancelled = 1;
            g_pHSlider->Deactivate();
        }
        slot = note->EquipSlot;
        if (slot < 0x1e) {
            g_pCharInfo->Inventory[slot] = (EQ_Item*)note;
            goto LAB_fda;
        }
        if (slot <= 0x154) {
            containerIndex = (short)((slot - 0x1e) / 10);
            slotIndex = (short)((slot - 0x1e) % 10);
            if (containerIndex == 0x1e)
                containerIndex = 0;
            container = (EQ_Container*)(g_pCharInfo->Inventory[containerIndex]);
            if (container == 0 || container->Type != 1) {
                ((UdpLibrary::UdpManager*)note)->ProcessIcmpErrors();   /* 0x0043777e */
                ::operator delete(note);
                errorPacket.oldNum = 0xfffffffe;
                errorPacket.newNum = 0xfffffffe;
                errorPacket.msg = 9;
                send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
                return 0;
            }
            container = (EQ_Container*)(g_pCharInfo->Inventory[containerIndex]);
            if (container == 0 || (int)container->items[slotIndex] != 0) {
                ((UdpLibrary::UdpManager*)note)->ProcessIcmpErrors();   /* 0x0043777e */
                ::operator delete(note);
                errorPacket.oldNum = 0xfffffffe;
                errorPacket.newNum = 0xfffffffe;
                errorPacket.msg = 10;
                send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
                return 0;
            }
            slotPtr = &container->items[slotIndex];
            goto LAB_fd8;
        } else {
            if (slot >= 0x7d0 && slot < 0x7d9) {
                g_pCharInfo->InventoryBankItem[(short)(slot - 2000)] = (EQ_Item*)note;
                goto LAB_fda;
            }
            if (slot >= 0x7ee) {
                containerIndex = (short)(((short)(slot - 2000) - 0x1e) / 10);
                slotIndex = (short)(((short)(slot - 2000) - 0x1e) % 10);
                container = (EQ_Container*)(g_pCharInfo->InventoryBankItem[containerIndex]);
                if (container == 0 || container->Type != 1) {
                    ((UdpLibrary::UdpManager*)note)->ProcessIcmpErrors();   /* 0x0043777e */
                    ::operator delete(note);
                    errorPacket.oldNum = 0xfffffffe;
                    errorPacket.newNum = 0xfffffffe;
                    errorPacket.msg = 0xb;
                    send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
                    return 0;
                }
                container = (EQ_Container*)(g_pCharInfo->InventoryBankItem[containerIndex]);
                if (container == 0 || (int)container->items[slotIndex] != 0) {
                    ((UdpLibrary::UdpManager*)note)->ProcessIcmpErrors();   /* 0x0043777e */
                    ::operator delete(note);
                    errorPacket.oldNum = 0xfffffffe;
                    errorPacket.newNum = 0xfffffffe;
                    errorPacket.msg = 0xc;
                    send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
                    return 0;
                }
                slotPtr = &container->items[slotIndex];
                goto LAB_fd8;
            } else {
                ((UdpLibrary::UdpManager*)note)->ProcessIcmpErrors();   /* 0x0043777e */
                ::operator delete(note);
                errorPacket.oldNum = 0xfffffffe;
                errorPacket.newNum = 0xfffffffe;
                errorPacket.msg = 0xd;
                send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
                return 0;
            }
        }
LAB_fd8:
        *(int*)slotPtr = (int)note;
LAB_fda:
        CheckDupLoreItems(g_pCharInfo);   // 0x004f13d2
 // g_CheckDupLore
        if (g_pCharInfo->Inventory[0] != 0)
            g_pDisplay->CursorHasItem = 1;
        return 1;
    }
    errorPacket.msg = 1000;
    errorPacket.oldNum = 0xfffffffe;
    errorPacket.newNum = 0xfffffffe;
    if (g_0x00798690 != 0)
        errorPacket.msg = 2000;
    send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
    return 0;
}
