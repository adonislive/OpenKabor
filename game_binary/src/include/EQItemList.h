// EQItemList.h -- shared class header.
// No base found (the ctor 0x004eed9d calls no known class ctor); `new 0xe0`. A ground item; 0x402C sends one whole.
// Members: Mac's EQItemList (eqmac.exe's _MAC_NET_MSG_MEMBERS_EQItemList table gives each name, offset and count;
// measured). Types are Mac's, except where noted: our readers' type wins.
#ifndef EQITEMLIST_H
#define EQITEMLIST_H

#include "CXStr.h"
#include "CXRect.h"
#include "EQ_Character.h"   // _GAMEBUFFINFO

class EQItemList {
public:
    EQItemList();                                                             // 0x004eed9d (the definer's ??0EQItemList@@QAE@XZ)
    ~EQItemList();                                                            // 0x004eee66 (the definer's ??1EQItemList@@QAE@XZ)
    int get_item(long);                                                       // 0x004eeec7 (Mac's and PPC's name and long; ours was get_item_or_EQ_Bag_AutoHelp, int)
    int* is_item_actor(int);                                                  // 0x004eeee3

    EQItemList*   prev;             // +0x00
    EQItemList*   next;             // +0x04
    short         record_nbr;       // +0x08  the item's ID (AutoGenInventory)
    long          serial_nbr;       // +0x0C
    int           zone_id;          // +0x10  Mac: EQZoneIndex
    int           my_actor;         // +0x14  Mac: void*; CDisplay::DeleteActor takes it as an int
    _GAMEBUFFINFO affect;           // +0x18  Mac: EQ_Affect; the item's 10-byte buff record (EQ_Equipment +0x114)
    _GAMEBUFFINFO con_affects[10];  // +0x22  the contents' buff records
    long          expires;          // +0x88  AutoGenInventory fills it from EQ_Item's Cost
    float         heading;          // +0x8C
    float         z;                // +0x90
    float         y;                // +0x94  Mac's x and y are EQPlayer.h's Y and X (Zeal's order), as in pack_physics
    float         x;                // +0x98
    char          actor_tag[30];    // +0x9C
    short         items_held[10];   // +0xBA  the contents' item IDs, -1 empty
    int           zonefile_index;   // +0xD0
    int           weight;           // +0xD4
    short         key;              // +0xD8
    unsigned long locked;           // +0xDC
};                                                                // 0xE0 bytes

// The item list: the EQItemList constructor stores itself here (MMOBUGS pinstEQItemList at the same address).
// An alias, so the link name stays g_0x007f949c.
#define g_pEQItemList g_0x007f949c   // 0x007f949c

#endif // EQITEMLIST_H
