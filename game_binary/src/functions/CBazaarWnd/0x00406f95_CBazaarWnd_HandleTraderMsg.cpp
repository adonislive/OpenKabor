#include "EQ_Item.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x00406f95 CBazaarWnd_HandleTraderMsg

#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // memset (the real C runtime header)
extern "C" void send_message(int, int, void*, int, int);   // 0x0054e51a; send_message
void __cdecl text_to_client(EQ_Character* entity, char* msg, int color);   // definer's C++ declaration; 0x004ef3e1

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (address taken)



#include "CBazaarWnd.h"
#include "Packets.h"   // bazaarCmd, bzrBuyMsg, bzrItemArrayMsg: message 0x4212
// 0x00406f95
void CBazaarWnd::HandleTraderMsg(bazaarCmd* messageData)   // 0x00406f95; message 0x4212: types 1, 3, 13 a bazaarCmd, 10 a bzrBuyMsg, 11 a bzrItemArrayMsg
{
    char messageBuffer[256];
    bazaarCmd traderPacket;   // type 0xB out

    short msgType = messageData->type;
    switch (msgType) {
    case 1:
        if (messageData->a != 0) {
            memset(&traderPacket, 0, sizeof(traderPacket));  // 0x005c6810
            AddBazaarText((char*)("Bazaar Trader Mode *ON*"), 0xd); // 0x00406cbd; 0x005fbc00
            TraderMode = 1;
            ToggleBzrItemActive(-1, 1); // 0x00407d7e
            UpdatePriceButtons(); // 0x004078ac
            traderPacket.type = 0xb;
            send_message((int)&g_world, OP_Trader, &traderPacket, sizeof(traderPacket), 1);   // 0x0054e51a
            return;
        }
        AddBazaarText((char*)("You must be in one of the bazaar merchant areas before you can make your items available to other players."), 0xd); // 0x00406cbd; 0x005fbb94
        return;
    case 2: {
        AddBazaarText((char*)("Bazaar Trader Mode *OFF*"), 0xd); // 0x00406cbd; 0x005fbc38
        text_to_client(g_pCharInfo, (char*)("Bazaar Trader Mode is now *OFF*"), 0xf);   // 0x004ef3e1; 0x005fbc18
        TraderMode = 0;
        UpdatePriceButtons(); // 0x004078ac
        int slot = 0;
        int n = 0x50;
        do {
            Entries[slot].Active = 0;
            slot++;
            n--;
        } while (n != 0);
        ToggleBzrItemActive(-1, 0); // 0x00407d7e
        return;
    }
    case 3: {
        EQ_Item* itemSel = SelectedItem;
        if (itemSel != 0) {
            switch (messageData->a) {
            case 0:
                ToggleBzrItemActive((int)itemSel->ID, 0); // 0x00407d7e
                AddBazaarText((char*)("Unable to add item to Bazaar List."), 0xf); // 0x00406cbd; 0x005fbc54
                break;
            case 1:
                ToggleBzrItemActive((int)itemSel->ID, 1); // 0x00407d7e
                sprintf(messageBuffer, "Price updated for item %s.", SelectedItem->Name);  // 0x005c5f6c; 0x005fbc78
                AddBazaarText(messageBuffer, 0xf); // 0x00406cbd
                break;
            case 2:
                ToggleBzrItemActive((int)itemSel->ID, 0); // 0x00407d7e
                sprintf(messageBuffer, "Item %s removed from bazaar list.", SelectedItem->Name);  // 0x005c5f6c; 0x005fbc94
                AddBazaarText(messageBuffer, 0xf); // 0x00406cbd
                break;
            case 3:
                ToggleBzrItemActive((int)itemSel->ID, 1); // 0x00407d7e
                sprintf(messageBuffer, "Item %s added to bazaar list.", SelectedItem->Name);  // 0x005c5f6c; 0x005fbcb8
                AddBazaarText(messageBuffer, 0xf); // 0x00406cbd
                break;
            }
        }
        UpdatePriceButtons(); // 0x004078ac
        return;
    }
    case 10: {
        unsigned short id = ((bzrBuyMsg*)messageData)->bzr_merc_id;
        EQPlayer* trader;
        if (id <= 0 || id >= 0x1388) trader = 0;
        else trader = g_EntityArray[id];
        if (trader != 0) {
            char* ps = GetPriceString(((bzrBuyMsg*)messageData)->ask_price); // 0x00406e6e
            sprintf(messageBuffer, "%s purchased %d %s for (%s).", trader->Name,  // 0x005c5f6c; 0x005fbcd8
                (int)((bzrBuyMsg*)messageData)->quantity, ((bzrBuyMsg*)messageData)->item_name, ps);
            AddBazaarText(messageBuffer, 0xf); // 0x00406cbd
        }
        RebuildItemArray(); // 0x00407293
        return;
    }
    case 11: {
        AddBazaarText((char*)("You have placed these items up for sale."), 0xf); // 0x00406cbd; 0x005fbda0
        int i = 0;
        int* mp = ((bzrItemArrayMsg*)messageData)->bzrItem;
        do {
            int v = *mp;
            if (v != 0) {
                int found = (int)ReturnItemByIndex(v);   // 0x00406df5; the item, used as its name (EQ_Item's first field) by %s
                if (found != 0) {
                    char* ps = GetPriceString(mp[0x50]); // 0x00406e6e; mp[0x50] is bzrPrice[i], 80 ints past bzrItem[i]
                    sprintf(messageBuffer, " %d.) %s (Price %s).", i + 1, found, ps);  // 0x005c5f6c; 0x005fbd88
                } else {
                    sprintf(messageBuffer, " %d.) Item NOT FOUND", i);  // 0x005c5f6c; 0x005fbd70
                }
                AddBazaarText(messageBuffer, 0xa); // 0x00406cbd
            }
            i++;
            mp++;
        } while (i < 0x50);
        AddBazaarText((char*)("The items listed above and high lighted in green can automatically be purchased by a buyer by right-clicking on you."), 0xa); // 0x00406cbd; 0x005fbcf8
        return;
    }
    case 13: {
        unsigned short id = (unsigned short)messageData->a;   // a spawn id in a's low word
        EQPlayer* player;
        if (id <= 0 || id >= 0x1388) player = 0;
        else player = g_EntityArray[id];
        if (player == 0) return;
        sprintf(messageBuffer, "%s is browsing your wares.", player->Name);  // 0x005c5f6c; 0x005fbdcc
        AddBazaarText(messageBuffer, 0xf); // 0x00406cbd
        return;
    }
    }
}
