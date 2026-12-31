#include "CInvSlotWnd.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Equipment.h"
// 0x00421d1e CInvSlot::SliderComplete
// thiscall, 1 stack param (RET 4)
// SEH frame from `new EQ_Equipment` exception safety
// Calls: __EH_prolog, MoveItem, op_new, EQ_Equipment ctor, memcpy, send_message





#include "CDisplay.h"



#include "EQ_PC.h"
#include "CInvSlotMgr.h"
extern "C" {
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); defined in CEverQuest_data.cpp
}

#include <string.h>  // memcpy (the real C runtime header)
extern "C" void send_message(void* world, int op, void* data, int len, int reliable) throw(int);  // 0x0054e51a; throw(int): the original called it as C++ (may throw), which keeps the EH state reset before memcpy -- C linkage alone drops it (294 B vs 298 B)

#include "CInvSlot.h"
   // definer's declaration (?MoveItem@CInvSlotMgr@@QAEHIHHH@Z)
void CInvSlot::SliderComplete(int qty)   // 0x00421d1e
{
    if (InvSlotWnd == 0) return;
    int EQType = InvSlotWnd->EQType;
    if (EQType == -1) return;
    EQ_Equipment* source = (EQ_Equipment*)Item;
    if (!source) return;

    int cellW = (char)(char)source->MaxCharges;
    int rows = (int)((unsigned char)(char)source->StackCount - 1) / cellW + 1;

    if (qty != 0) {
        if (qty >= rows) {
            g_pInvSlotMgr->MoveItem(EQType, 0, 1, 1);   // 0x0063d6b4
        } else {
            EQ_Equipment* newItem = new EQ_Equipment;
            memcpy(newItem, source, 0x168);  // 0x005c6c50
            char prod = *(volatile signed char*)&source->MaxCharges * qty;   // MaxCharges read through a qualified pointer on purpose (measured): the plain field read changes the code
            newItem->StackCount = prod;
            g_pCharInfo->Inventory[0] = (EQ_Item*)newItem;
            source->StackCount -= newItem->StackCount;

            moveItem packet;   // message 0x412C
            packet.from = EQType;
            packet.to = 0;
            packet.qty = qty;
            send_message(&g_world, OP_MoveItem, &packet, sizeof(packet), 1);   // 0x0054e51a

            InvSlotWnd->Quantity = rows - qty;
        }
    }

    if (((EQ_Equipment*)g_pCharInfo->Inventory[0])) {
        g_pDisplay->CursorHasItem = 1;
    }
}
