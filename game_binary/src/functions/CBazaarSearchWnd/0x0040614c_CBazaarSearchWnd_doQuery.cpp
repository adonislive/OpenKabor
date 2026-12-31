#include <string.h>  // strcpy (the real C runtime header)
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <stdlib.h>  // atoi (the real C runtime header)
extern const short g_0x005e3844[];   // 0x005e3844 (0x005e3842)  // .rdata tables: the binary keeps them read-only, so const
extern const short g_0x005e390c[];   // 0x005e390c (0x005e390a)
extern const short g_0x005e3980[];   // 0x005e3980 (0x005e397e)
extern const short g_0x005e39d4[];   // 0x005e39d4 (0x005e39d2)
extern const short g_0x005e3a30[];   // 0x005e3a30 (0x005e3a2e)
#include "CListWnd.h"
#include "CBazaarSearchWnd.h"
#include "Packets.h"   // BazaarSearchRequestPacket, message 0x4211 out
#include "CEditWnd.h"
#include "CComboWnd.h"
// 0x0040614c CBazaarSearchWnd_doQuery
// Zeal's name at this address (game_ui.h:1318, void doQuery()); Mac, PPC and MMOBUGS's list have it too; ours: PerformBazaarSearch.
// It builds the bazaar search request from the comboboxes and inputs and sends it (message 0x4211, command 7).

extern "C" void* memset(void*, int, unsigned int);

extern "C" char  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" class EQPlayer* GetPlayerFromName(const char*);   // 0x005081db
extern "C" void  send_message(int, int, char*, int, int);   // 0x0054e51a

#include "CXStr.h"
#include "EQPlayer.h"





void CBazaarSearchWnd::doQuery()   // 0x0040614c
{
    BazaarSearchRequestPacket packet;   // message 0x4211, command 7: a search
    char searchString[0x20];

    memset(&packet, 0, sizeof(packet));

    int typeFilter = -1;
    int statFilter = -1;
    int slotFilter = -1;
    int classFilter = -1;
    int raceFilter = -1;
    int minPrice = 0;
    int maxPrice = 0;
    short traderId = 0;

    ItemList->DeleteAll();

    strcpy(searchString, ItemNameInput->GetWindowTextA().operator char*());  // 0x005c63c0; 0x00577e80

    if (RaceSlotCombobox->GetCurChoice() != 0) { // 0x005a18a0
        int n = RaceSlotCombobox->GetCurChoice(); // 0x005a18a0
        raceFilter = (g_0x005e3980 - 1)[n * 3];   // = 0x005e397e + n * 6
    }

    if (ClassSlotCombobox->GetCurChoice() != 0) { // 0x005a18a0
        int n = ClassSlotCombobox->GetCurChoice(); // 0x005a18a0
        classFilter = (g_0x005e39d4 - 1)[n * 3];   // = 0x005e39d2 + n * 6
    }

    if (StatSlotCombobox->GetCurChoice() != 0) { // 0x005a18a0
        int n = StatSlotCombobox->GetCurChoice(); // 0x005a18a0
        statFilter = (g_0x005e3a30 - 1)[n * 3];   // = 0x005e3a2e + n * 6
        ItemList->SetColumnLabel(3, StatSlotCombobox->GetCurChoiceText()); // 0x005a18b0 // 0x0057a210
    }

    if (ItemSlotCombobox->GetCurChoice() != 0) { // 0x005a18a0
        int n = ItemSlotCombobox->GetCurChoice(); // 0x005a18a0
        slotFilter = (g_0x005e390c - 1)[n * 3];   // = 0x005e390a + n * 6
    }

    if (ItemTypeCombobox->GetCurChoice() != 0) { // 0x005a18a0
        int n = ItemTypeCombobox->GetCurChoice(); // 0x005a18a0
        typeFilter = (g_0x005e3844 - 1)[n * 3];   // = 0x005e3842 + n * 6
    }

    if (MaxPriceInput != 0) {
        maxPrice = atoi(MaxPriceInput->GetWindowTextA().operator char*());  // 0x005c67f6; 0x00577e80
    }

    if (MinPriceInput != 0) {
        minPrice = atoi(MinPriceInput->GetWindowTextA().operator char*());  // 0x005c67f6; 0x00577e80
    }

    EQPlayer* player = GetPlayerFromName(((CXStr*)(&PlayersCombobox->GetCurChoiceText()))->operator char*()); // 0x005081db; 0x00577e80 // 0x005a18b0

    if (player != 0) {
        traderId = (short)player->SpawnId;
    }

    packet.BSRClass   = (short)classFilter;
    packet.BSRRace    = (short)raceFilter;
    packet.BSRSlot    = (short)slotFilter;
    packet.BSRStat    = (short)statFilter;
    packet.BSRType    = (short)typeFilter;
    packet.BSRPriceL  = minPrice;
    packet.BSRPriceH  = maxPrice;
    packet.BSRTraderID = traderId;

    strcpy(packet.BSRName, searchString);  // 0x005c63c0

    packet.BSRCommand = 7;

    send_message((int)&g_world, OP_BazaarSearch, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
}
