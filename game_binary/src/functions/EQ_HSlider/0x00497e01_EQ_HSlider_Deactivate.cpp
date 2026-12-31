#include "EqSoundManager.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x00497e01 EQ_HSlider_Deactivate
#include <string.h>  // memset (the real C runtime header)
#include "EQ_Main.h"
extern "C" int g_0x007f950c;  // GuildChest
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void send_message(int*, int, void*, int, int); // 0x0054e51a; send_message/OpCode

#include "EQ_Overlay.h"

// 0x00497e01 EQ_HSlider_Deactivate
#include "EQ_HSlider.h"
#include "Packets.h"   // moveMoney 0x412D, retHouseMoney 0x4111 (out)
void EQ_HSlider::Deactivate()   // 0x00497e01
{
    moveMoney     moveMsg;    // message 0x412D: these coins onto the cursor
    retHouseMoney closeMsg;   // message 0x4111 (a house-bank move): the coin type and the amount left in CoinSource

    memset(&moveMsg, 0, sizeof(moveMsg));  // 0x005c6810
    EQ_Overlay::Deactivate(); // 0x0046a4f9

    if (g_pEQMain != 0)
        g_pEQMain->NeedsRedraw = 1;

    if (Cancelled != 0) {
        HouseBankMove = 0;
        Cancelled = 0;
        Amount = 0;
    } else {
        if (Amount > 0 && Amount <= *CoinSource) {
            g_pEqSoundManager->WavePlay(0x8a, 0); // 0x004d518b
            g_pDisplay->CursorMoneyType = (char)CoinType;
            *CoinSource -= Amount;
            unsigned char coinType = CoinType;
            if (coinType == 1) {
                g_pCharInfo->CursorPlatinum = Amount;
            } else if (coinType == 2) {
                g_pCharInfo->CursorGold = Amount;
            } else if (coinType == 3) {
                g_pCharInfo->CursorSilver = Amount;
            } else if (coinType == 4) {
                g_pCharInfo->CursorCopper = Amount;
            }
            moveMsg.from = CoinContainerId;
            moveMsg.to = 0;
            coinType = CoinType;
            switch (coinType) {
                case 1: moveMsg.typeFrom = 3; break;
                case 2: moveMsg.typeFrom = 2; break;
                case 3: moveMsg.typeFrom = 1; break;
                case 4: moveMsg.typeFrom = 0; break;
            }
            moveMsg.typeTo = moveMsg.typeFrom;
            moveMsg.amt = Amount;
            send_message(&g_world, OP_MoveCoin, &moveMsg, sizeof(moveMsg), 1);   // 0x0054e51a
        }
        if (HouseBankMove != 0) {
            closeMsg.id = g_pSelf->SpawnId;
            closeMsg.sernbr = *(short*)(g_0x007f950c + 0x62);
            closeMsg.type = CoinType - 1;
            closeMsg.qty = *CoinSource;
            send_message(&g_world, OP_HouseMoney, &closeMsg, sizeof(closeMsg), 1);   // 0x0054e51a
        }
        HouseBankMove = 0;
    }
}
