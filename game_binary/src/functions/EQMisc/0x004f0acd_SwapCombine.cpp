#include "EQ_Equipment.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x004f0acd SwapCombine
#include "EQMisc.h"
extern "C" void send_message(int, int, int, int, int);  // 0x0054e51a; send_message/OpCode
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x004f0acd
int SwapCombine(EQ_Item** sourceItemPtrPtr_, EQ_Item** destItemPtr_, short sourceSlotId, short destSlotId)   // 0x004f0acd (was g_0x004f0acd taking int* x2, now the Mac / PPC name and types)
{
    int* sourceItemPtrPtr = (int*)sourceItemPtrPtr_;   // the body reads them as int*
    int* destItemPtr = (int*)destItemPtr_;
    moveItem msg;   // message 0x412C

    EQ_Equipment* sourceItem = (EQ_Equipment*)*sourceItemPtrPtr;
    EQ_Equipment* destItem = (EQ_Equipment*)*destItemPtr;
    if (sourceItem != 0 && destItem != 0
        && IsStackable(sourceItem) != 0   // 0x004f0bd4
        && (unsigned short)sourceItem->ID == (unsigned short)destItem->ID)
    {
        unsigned char destStack = destItem->StackCount;
        short room = (short)((char)destItem->MaxCharges * 0x14 - (unsigned short)destStack);
        unsigned char sourceStack = sourceItem->StackCount;
        short stackCount;
        if ((short)(unsigned short)sourceStack > room) {
            sourceItem->StackCount = (char)(sourceStack - (char)room);
            destItem->StackCount += (char)room;
            stackCount = (short)(room / (char)(char)sourceItem->MaxCharges);
        } else {
            destItem->StackCount = (unsigned char)(sourceStack + destStack);
            stackCount = (short)(sourceItem->StackCount / (char)(char)sourceItem->MaxCharges);
            ::operator delete((void *)(sourceItem));  // 0x005c63b3
            sourceItem = 0;
        }
        if (sourceSlotId >= 0 && stackCount > 0) {
            msg.from = (int)sourceSlotId;
            msg.to = (int)destSlotId;
            msg.qty = (int)stackCount;
            send_message((int)&g_world, OP_MoveItem, (int)&msg, sizeof(msg), 1);   // 0x0054e51a
        }
        *sourceItemPtrPtr = (int)sourceItem;
        *destItemPtr = (int)destItem;
        return stackCount != 0;
    }
    return 0;
}
