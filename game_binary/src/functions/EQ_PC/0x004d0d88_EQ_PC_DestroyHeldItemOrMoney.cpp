#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x004d0d88 EQ_PC_DestroyHeldItemOrMoney
// v14: V12 (path 4 uses coinCopper for early return) + V2 (msg.amt = coinAmount OUTSIDE if)
//      hopes to combine outer check preservation with MOV hoist between CMP and JLE.

extern "C" void send_message(int* connectionPtr, int opCode, void* messageData, int messageSize, int isReliable);   // 0x0054e51a


extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQ_PC.h"
#include "Packets.h"   // moveItem 0x412C, moveMoney 0x412D (out)
// 0x004d0d88

void EQ_PC::DestroyHeldItemOrMoney()
{
    if (Inventory[0] != 0) {
        moveItem msg;   // message 0x412C: the cursor item (slot 0) destroyed (to -1)
        msg.to = -1;
        msg.from = 0;
        msg.qty = 0;
        send_message(&g_world, OP_MoveItem, &msg, sizeof(msg), 1);   // 0x0054e51a
        g_pDisplay->CursorHasItem = 0;
        ::operator delete(Inventory[0]);  // 0x005c63b3
        Inventory[0] = 0;
        return;
    }

    if (g_pDisplay->CursorMoneyType != 0) {
        moveMoney msg;   // message 0x412D: the cursor coins destroyed (to -1)
        msg.to = -1;
        msg.amt = 0;
        msg.from = 0;
        msg.typeFrom = 0;

        int coinAmount = CursorPlatinum;
        if (coinAmount > 0) {
            msg.typeFrom = 3;
        } else {
            coinAmount = CursorGold;
            if (coinAmount > 0) {
                msg.typeFrom = 2;
            } else {
                coinAmount = CursorSilver;
                if (coinAmount > 0) {
                    msg.typeFrom = 1;
                } else {
                    if (CursorCopper <= 0) return;
                    coinAmount = CursorCopper;
                    msg.typeFrom = 0;
                }
            }
        }
        msg.amt = coinAmount;
        if (coinAmount > 0) {
            msg.typeTo = msg.typeFrom;
            send_message(&g_world, OP_MoveCoin, &msg, sizeof(msg), 1);   // 0x0054e51a
            g_pDisplay->CursorMoneyType = 0;
            CursorPlatinum = 0;
            CursorGold = 0;
            CursorSilver = 0;
            CursorCopper = 0;
        }
    }
}
