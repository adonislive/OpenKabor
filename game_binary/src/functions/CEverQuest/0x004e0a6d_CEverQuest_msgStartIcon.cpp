#include "EQ_HSlider2.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_PC.h"
extern int g_0x00798690; // g_movementSpeedModifier
extern int g_0x00799730; // weather_received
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
int CEverQuest::msgStartIcon(void* msg)   // 0x004e0a6d
{
    EQ_Container* container = new EQ_Container;
    if (container == 0)
        return 0;

    memcpy(container, msg, 0x114);  // 0x005c6c50

    eq_exception errorPacket;   // message 0x4148: the reply when the server's container can't be placed (msg = the reason)
    char tokbuf[512];
    int result;
    short slot;
    EQ_Item** p;
    int i;

    if (g_0x00799730 == 0 && g_0x00798690 == 0) {
        if (container->ID == 0) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
            container->~EQ_Container();
            ::operator delete(container);
            errorPacket.oldNum = 0xfffffffe;
            errorPacket.newNum = 0xfffffffe;
            errorPacket.msg = 0xe;
            send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
            return 0;
        }
        if (g_bNewUI == 0 && GameState == 5 &&
            (&g_0x0079541c)[container->IconID] == 0) {
            build_token_string_PARAM((char*)(tokbuf), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa((int)container->ID, (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
            g_pEverQuest->dsp_chat(tokbuf, 0xd, 1); // 0x00537f99
            container->IconID = 500;
        }
        container->isOpen = 0;
        for (i = 0; i < 10; i++)
            container->items[i] = 0;

        if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
            g_pHSlider2->Deactivate();

        result = 1;
        if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
            g_pHSlider->Cancelled = 1;
            g_pHSlider->Deactivate();
        }

        slot = container->EquipSlot;
        if (slot < 0x1e) {
            p = &g_pCharInfo->Inventory[slot];
            if (*p == 0)
                goto assign;
            container->~EQ_Container();
            ::operator delete(container);
            errorPacket.oldNum = 0xfffffffe;
            errorPacket.newNum = 0xfffffffe;
            errorPacket.msg = 0xf;
            send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), result);   // 0x0054e51a
            return 0;
        }
        if (slot < 0x7d0 || slot >= 0x7d9)
            goto err_11;
        p = &g_pCharInfo->InventoryBankItem[(short)(slot - 0x7d0)];
        if (*p == 0)
            goto assign;
        goto err_10;
assign:
        *(int*)p = (int)container;
        CheckDupLoreItems(g_pCharInfo);   // 0x004f13d2
 // g_CheckDupLore
        if (g_pCharInfo->Inventory[0] != 0)
            g_pDisplay->CursorHasItem = 1;
        return result;
err_10:
        container->~EQ_Container();
        ::operator delete(container);
        errorPacket.oldNum = 0xfffffffe;
        errorPacket.newNum = 0xfffffffe;
        errorPacket.msg = 0x10;
        send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), result);   // 0x0054e51a
        return 0;
err_11:
        container->~EQ_Container();
        ::operator delete(container);
        errorPacket.oldNum = 0xfffffffe;
        errorPacket.newNum = 0xfffffffe;
        errorPacket.msg = 0x11;
        send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), result);   // 0x0054e51a
        return 0;
    } else {
        errorPacket.msg = 1000;
        errorPacket.oldNum = 0xfffffffe;
        errorPacket.newNum = 0xfffffffe;
        if (g_0x00798690 != 0)
            errorPacket.msg = 2000;
        send_message((void*)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
    }
    return 0;
}
