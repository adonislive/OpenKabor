#include "EQ_Bag.h"
#include "Packets.h"   // nameInt, message 0x41B4 in and 0x41B6 out
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Book.h"
#include "CDisplay.h"
#include "EQ_Container.h"
// 0x004e3f98 msg_delete_bitem

#include <string.h>  // strcpy, strcmp (the real C runtime header)
#include "EQ_PC.h"
extern "C" unsigned char g_0x008092d8;   // is_new_ui
#include "EQ_Main.h"
#include "EQMisc.h"   // g_bNewUI
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void  __cdecl send_message(int, int, char*, int, int);  // 0x0054e51a; send_message


#pragma optimize("y", off)
void __cdecl msg_delete_bitem(nameInt* msg)   // 0x004e3f98; message 0x41B4
{
    nameInt reply;
    int containerSlotIndex;

    if (g_pCharInfo == 0)
        return;
    if (strcmp(g_pCharInfo->Name, msg->name) != 0)  // 0x005c6940
        return;

    for (int i = 0; i < 8; i++) {
        EQ_Container* itemPtr = (EQ_Container*)(g_pCharInfo->InventoryBankItem[i]);
        if (itemPtr == 0)
            continue;
        if (itemPtr->InstanceId == msg->value) {
            if (g_bNewUI == 0) {
                if (g_pBag1->Active != 0) {
                    EQ_Container* it = g_pBag1->Container;
                    if ((int)it == (int)itemPtr) {
                        it->isOpen = 0;
                        g_pBag1->Deactivate();
                        g_pBag1->Container = 0;
                    }
                }
                if (g_pBag2->Active != 0) {
                    EQ_Container* it = g_pBag2->Container;
                    if ((int)it == (int)g_pCharInfo->InventoryBankItem[i]) {
                        it->isOpen = 0;
                        g_pBag2->Deactivate();
                        g_pBag2->Container = 0;
                    }
                }
                if (g_pBook->Active != 0) {
                    if ((int)g_pBook->Item == (int)g_pCharInfo->InventoryBankItem[i]) {
                        g_pBook->Deactivate();
                        g_pBook->Item = 0;
                    }
                }
                g_pEQMain->NeedsRedraw = 1;
            }
            ::operator delete(((void*)g_pCharInfo->InventoryBankItem[i]));  // 0x005c63b3
            g_pCharInfo->InventoryBankItem[i] = 0;
            if (i == 0)
                g_pDisplay->CursorHasItem = 0;
            strcpy(reply.name, msg->name);  // 0x005c63c0
            reply.value = i;
            send_message((int)&g_world, OP_DeleteBankItemReply, (char*)&reply, 0x44, 1);   // 0x0054e51a
        } else if (itemPtr->Type == 1) {
            containerSlotIndex = 0;
            if (containerSlotIndex < (int)itemPtr->Capacity) {
                EQ_Item** containerItemPtr = &itemPtr->items[0];
                do {
                    int item = (int)*containerItemPtr;
                    if (item != 0 && ((EQ_Item*)item)->InstanceId == msg->value) {
                        if (g_pBook->Active != 0) {
                            if ((int)g_pBook->Item == item) {
                                g_pBook->Deactivate();
                                g_pBook->Item = 0;
                            }
                        }
                        ::operator delete((void*)*containerItemPtr);  // 0x005c63b3
                        *containerItemPtr = 0;
                        strcpy(reply.name, msg->name);  // 0x005c63c0
                        reply.value = containerSlotIndex + i * 10 + 30;
                        send_message((int)&g_world, OP_DeleteBankItemReply, (char*)&reply, 0x44, 1);   // 0x0054e51a
                        if (g_pEQMain != 0)
                            g_pEQMain->NeedsRedraw = 1;
                    }
                    containerSlotIndex++;
                    containerItemPtr++;
                } while (containerSlotIndex < (int)itemPtr->Capacity);
            }
        }
    }
}
#pragma optimize("", on)
