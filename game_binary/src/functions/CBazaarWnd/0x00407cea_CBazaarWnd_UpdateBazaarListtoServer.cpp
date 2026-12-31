#include "EQ_PC.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

// 0x00407cea CBazaarWnd_UpdateBazaarListtoServer
// PPC's and MMOBUGS's list's name (EQClasses.h:815, int UpdateBazaarListtoServer(void)); ours: SubmitBazaarItems. It builds
// a bzrItemArrayMsg (message 0x4212, type 1) from the 80 Entries whose price is not 0, marks them active and sends it.
// Caller: WndNotification 0x00407e47.
extern "C" char g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" void __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a

#include "EQ_Character.h"

#pragma optimize("y", off)
#include "CBazaarWnd.h"
int CBazaarWnd::UpdateBazaarListtoServer()   // 0x00407cea
{
    bzrItemArrayMsg packet;   // message 0x4212, type 1: the items put up for sale and their prices
    char hasItems = 0;
    EQ_PC* charInfo = g_pCharInfo;
    if (charInfo == 0 || charInfo->IsSpecialBazaarSpot(charInfo->SpawnInfo) != 0) { // 0x004bd927
        int slot = 0;
        int* destId = packet.bzrItem;   // destId[80] is the same entry's bzrPrice (bzrPrice follows bzrItem[80])
        int count = 80;
        do {
            if (Entries[slot].Price != 0) {
                destId[80] = Entries[slot].Price;
                *destId = Entries[slot].ItemId;
                Entries[slot].Active = 1;
                hasItems = 1;
                destId++;
            }
            slot++;
            count--;
        } while (count != 0);
        if (hasItems) {
            packet.msg_type = 1;
            send_message((int)&g_world, OP_Trader, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
            return 1;
        }
        return -2;
    }
    return -1;
}
#pragma optimize("y", on)
