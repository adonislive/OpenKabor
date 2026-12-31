#include "EQ_Item.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <string.h>  // memset (the real C runtime header)
#include "CBazaarWnd.h"
extern "C" char g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a


#include "Packets.h"   // bazaarCmd, bzrItemUpdateMsg: message 0x4212 out
#include "CSidlScreenWnd.h"
int CBazaarWnd::WndNotification(CXWnd* sourceWindow, unsigned int notificationType, void* notificationData)   // 0x00407e47
{
    int toggleId;
    char* msg;

    if (notificationType == 1) {
        if ((int)sourceWindow == (int)SetPriceButton) {
            bzrItemUpdateMsg update;   // message 0x4212, type 3: an item's price
            int qty = GetPrice(); // 0x00407caf
            if (SelectedSlot == -1) goto L4080d3;
            if (!StoreSelectedPrice()) goto L4080d3; // 0x004077f9
            if (TraderMode != 0 && Entries[SelectedSlot].Active != 0) goto LarmA;
            if (TraderMode == 0) goto L4080d3;
            AddBazaarText("Click Add to add this item to your bazaar list.", 0xf); // 0x00406cbd; 0x005fc024
            goto L4080d3;
LarmA:
            update.ask_price = qty;
            update.item_id = SelectedItem->ID;
            update.msg_type = 3;
            send_message((int)&g_world, OP_Trader, (char*)&update, sizeof(update), 1);   // 0x0054e51a
            AddBazaarText("Price change updated to your bazaar list.", 0xf); // 0x00406cbd; 0x005fc054
            goto L4080d3;
        }
        if ((int)sourceWindow == (int)AddButton) {
            int qty = GetPrice(); // 0x00407caf
            if (qty != 0 && SelectedItem != 0 && TraderMode != 0) {
                bzrItemUpdateMsg update;   // type 3: an item's price
                update.ask_price = qty;
                update.item_id = SelectedItem->ID;
                update.msg_type = 3;
                send_message((int)&g_world, OP_Trader, (char*)&update, sizeof(update), 1);   // 0x0054e51a
            }
            goto L4080d3;
        }
        if ((int)sourceWindow == (int)RemoveButton) {
            bzrItemUpdateMsg update;   // type 3, price 0: off the list
            if (SelectedItem == 0) return 0;
            if (TraderMode == 0) return 0;
            update.ask_price = 0;
            update.item_id = SelectedItem->ID;
            update.msg_type = 3;
            send_message((int)&g_world, OP_Trader, (char*)&update, sizeof(update), 1);   // 0x0054e51a
            ToggleBzrItemActive(SelectedItem->ID, 0); // 0x00407d7e
            goto Lret0;
        }
        if ((int)sourceWindow == (int)StartButton) {
            int r = UpdateBazaarListtoServer(); // 0x00407cea
            if (r == -1) {
                AddBazaarText("To start the bazaar feature, you must stand under one of the rows of trader stalls.", 0xf); // 0x00406cbd; 0x005fbfd0
            } else {
                if (r != -2) return 0;
                AddBazaarText("To become a merchant you must assign a price to an item in your list. Do this by selecting an item, then selecting a money amount, and then clicking set price.", 0xf); // 0x00406cbd; 0x005fbf30
            }
            return 0;
        }
        if ((int)sourceWindow == (int)ListButton) {
            bazaarCmd cmd;   // type 0xB
            if (TraderMode == 0) return 0;
            memset(&cmd, 0, sizeof(cmd));  // 0x005c6810
            cmd.type = 0xb;
            send_message((int)&g_world, OP_Trader, (char*)&cmd, sizeof(cmd), 1);   // 0x0054e51a
            return 0;
        }
        if ((int)sourceWindow == (int)ClearButton) {
            Price = 0;
            UpdateButtons(); // 0x00407700
            if (SelectedSlot != -1 && StoreSelectedPrice() && TraderMode != 0) { // 0x004077f9
                bzrItemUpdateMsg update;   // type 3, price 0
                update.ask_price = 0;
                update.item_id = SelectedItem->ID;
                update.msg_type = 3;
                send_message((int)&g_world, OP_Trader, (char*)&update, sizeof(update), 1);   // 0x0054e51a
                ToggleBzrItemActive(SelectedItem->ID, 0); // 0x00407d7e
            }
L4080d3:
            UpdatePriceButtons(); // 0x004078ac
            return 0;
        }
        if ((int)sourceWindow == (int)EndButton) {
            bazaarCmd cmd;   // type 2: trader mode off
            memset(&cmd, 0, sizeof(cmd));  // 0x005c6810
            cmd.type = 2;
            send_message((int)&g_world, OP_Trader, (char*)&cmd, sizeof(cmd), 1);   // 0x0054e51a
            {
                int slot = 0;
                int n = 0x50;
                do {
                    Entries[slot].Active = 0;
                    slot++;
                } while (--n != 0);
            }
            ToggleBzrItemActive(-1, 0); // 0x00407d7e
            return 0;
        }
        for (int i = 0; i < 4; i++) {
            if ((int)sourceWindow == (int)Money[i]) {
                ClickedMoneyButton(i, -1); // 0x00407bf3
                return 0;
            }
        }
    }
    else if (notificationType != 3 && notificationType == 0x1d && MoneyButton != -1) {
        ClickedMoneyButton(MoneyButton, *((int*)notificationData)); // 0x00407bf3
        MoneyButton = -1;
Lret0:
        return 0;
    }

    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sourceWindow, notificationType, ((int*)notificationData)); // 0x0056e920
}
