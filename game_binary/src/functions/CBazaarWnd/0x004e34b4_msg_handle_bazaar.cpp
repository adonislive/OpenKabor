#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CBazaarSearchWnd.h"
#include "CBazaarWnd.h"
#include "Packets.h"   // bazaarCmd, messages 0x4211 / 0x4212


#include "CEverQuest.h"
extern "C" char strings_TypeBazaarToBeginViewingItemsForSaleOrTy[];   // 0x00609404

// 0x004e34b4 msg_handle_bazaar
// Mac and PPC name it, msg_handle_bazaar(connection_t*, ...), a connection handler; ours was CBazaarWnd_HandleBazaarMsg.
// Mac's CBazaarSearchWnd::HandleBazaarMsg(char*) is another function, the member 0x004060b5.
#pragma optimize("y", off)
extern "C" void __cdecl msg_handle_bazaar(connection_t* connection, unsigned int messageType, char* data, unsigned int dataLen)   // 0x004e34b4; messages 0x4211 / 0x4212: every form starts with the short type
{
    bazaarCmd* messageData = (bazaarCmd*)data;   // the message's record
    char messageBuffer[512];
    if (g_pCharInfo != 0) {
        if (messageData->type == 9) {
            g_pEverQuest->dsp_chat(strings_TypeBazaarToBeginViewingItemsForSaleOrTy + 156, 0xa, 1); // 0x00537f99; 0x006094a0
            sprintf(messageBuffer, strings_TypeBazaarToBeginViewingItemsForSaleOrTy + 100, messageData->a, messageData->b);  // 0x005c5f6c; 0x00609468
            g_pEverQuest->dsp_chat(messageBuffer, 0xa, 1); // 0x00537f99
            g_pEverQuest->dsp_chat(strings_TypeBazaarToBeginViewingItemsForSaleOrTy, 0xa, 1); // 0x00537f99; 0x00609404
        } else if (messageType == OP_Trader) {
            ((CBazaarWnd*)((*(CBazaarWnd**)&g_pBazaarWnd)))->HandleTraderMsg(messageData);   // the 0x4212 forms (bzrItemArrayMsg, bzrItemUpdateMsg, bzrBuyMsg, bazaarCmd) // 0x00406f95
        } else if (messageType == OP_BazaarSearch) {
            ((CBazaarSearchWnd*)((*(CBazaarSearchWnd**)&g_pBazaarSearchWnd)))->HandleBazaarMsg((BazaarSearchResponsePacket*)messageData); // 0x004060b5; the 0x4211 forms (BazaarSearchResponsePacket, bazaarCmd)
        }
    }
}
#pragma optimize("y", on)
