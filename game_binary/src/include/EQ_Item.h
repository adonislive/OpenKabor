// EQ_Item.h -- shared class header.
// The 0xE4 header every item starts with. No vtable, no ctor; items are built as EQ_Equipment (Type 0, 0x168),
// EQ_Container (Type 1, 0x114) or EQ_Note (Type 2, 0x108). The value methods read SellRate only after testing Type.

#ifndef EQ_ITEM_H
#define EQ_ITEM_H

class EQ_Item {   // 0xE4 bytes
public:
    char          Name[0x40];        // +0x000  strcpy target in the ctors; EQ_ItemData shows it
    char          LoreName[0x50];    // +0x040  first char is a flag: * LORE ITEM, ~ PENDING LORE, # ARTIFACT, & SUMMONED
    char          IDFile[0x10];      // +0x090  CDisplay::HandleMaterial; the ctor strcpy
    unsigned char Unknown0a0[0x0A];  // +0x0A0  no access
    unsigned char Unknown0AA;        // +0x0AA  still unknown because nothing in our code reads or writes it. Zeal: InstrumentType, marked "check" there; BardType at +0x162 is the instrument type our code reads
    unsigned char Unknown0AB;        // +0x0AB  still unknown because nothing in our code reads or writes it. Zeal: Summoned, marked "check" there; the client takes SUMMONED from LoreName
    unsigned char Unknown0AC;        // +0x0AC  still unknown because nothing in our code reads or writes it. Zeal: Lore, marked "check" there; the client takes LORE from LoreName
    unsigned char Unknown0AD;        // +0x0AD  Zeal "Magic", marked "check" there; no access. MAGIC ITEM is read from +0xFE
    unsigned char Weight;            // +0x0AE  printed as "WT: %4.1f"; cur_encumbrance
    unsigned char NoRent;            // +0x0AF  0 prints "NO RENT"
    unsigned char NoDrop;            // +0x0B0  CanDrop reads it; prints "NO DROP"
    unsigned char Size;              // +0x0B1  0 TINY, 1 SMALL, 2 MEDIUM, 3 LARGE, else GIANT; CanGoInBag
    unsigned char Type;              // +0x0B2  0 EQ_Equipment, 1 EQ_Container, 2 EQ_Note
    unsigned char Unknown0B3;        // +0x0B3  no access
    short         ID;                // +0x0B4  item number; 0 means a bogus item (string 0x556). IsSpecialNoDrop compares it as a signed short; Zeal says WORD
    short         IconID;            // +0x0B6  icon number; every read is sign-extended
    short         EquipSlot;         // +0x0B8  list slot: merchant index into ItemList; every read and the ctor write are 16-bit
    short         Unknown0BA;        // +0x0BA  no access
    unsigned int  EquipableSlots;    // +0x0BC  bit mask printed after "Slot:"
    int           Cost;              // +0x0C0  all the value methods read it
    float         Unknown0C4;        // +0x0C4  still unknown because only the EQ_Equipment ctor stores it (0.0) and nothing reads it. Zeal: Price, "needs confirm"
    float         Unknown0C8;        // +0x0C8  the ctor stores 0.0; no reader
    float         Unknown0CC;        // +0x0CC  the ctor stores 0.0; no reader
    float         Unknown0D0;        // +0x0D0  the ctor stores 0.0; no reader
    int           InstanceId;        // +0x0D4  UseCharge(itemId) and ApplyPoison take it; msg_delete_iitem 0x004e3c33 matches it against the packet
    unsigned char Unknown0D8[0x04];  // +0x0D8  no access
    short         Unknown0DC;        // +0x0DC  CItemDisplayWnd::WndNotification links the shown item into chat only while it is 0; still unknown because that test is its only use and nothing in our code writes it
    unsigned char Unknown0DE[0x06];  // +0x0DE  no access

    // ---- methods (all byte-matched; __thiscall) ----
    int   Platinum();                   // 0x004cda09  (22B)  Cost/1000 (MMOBUGS's list's name; ours: ValueSRent_plat)
    int   Gold();                       // 0x004cda1f  (30B)  (Cost%1000)/100 (MMOBUGS's list's name; ours: ValueSRent_gold)
    int   Silver();                     // 0x004cda3d  (28B)  (Cost%100)/10 (MMOBUGS's list's name; ours: ValueSRent_silver)
    int   Copper();                     // 0x004cda59  (22B)  Cost%10 (MMOBUGS's list's name; ours: ValueSRent_copper)
    int   ValueBuy(float discount, long quantity);  // 0x004cda6f  (87B)
    int   ValueSell(float discount, long quantity); // 0x004cdac6  (73B)
    char* ValueSSell(float val, long qty);          // 0x004cdb0f  (411B)  returns its text buffer (E2: was int)
    char* ValueSBuy(float val, long qty);           // 0x004cdcaa  (411B)  returns its text buffer (E2: was int)
    char* ValueSRent();                 // 0x004cde45  (420B)
    bool  IsSpecialNoDrop();            // 0x004cdfe9  (1114B)
};

// Item globals: the link names stay g_0x...
#define g_pUnarmedWeapon g_0x0079129c   // EQ_Equipment*: the EQPlayer ctor news it; DoAttack fills in Damage, Skill and AttackDelay when no weapon is held
#define g_pReceivedItem  g_0x0076ebb0   // EQ_Item*: the item message handlers leave each incoming item here
#define g_LimboItems     g_0x00798a24   // EQ_Item*[36]: items waiting for the cursor; msg_move_item fills it, ProcessLimboBuffer empties it

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Item* g_0x0076ebb0;   // g_pReceivedItem
extern "C" EQ_Item* g_0x00798a24[36];   // g_LimboItems
class EQ_Equipment; extern "C" EQ_Equipment* g_0x0079129c;   // g_pUnarmedWeapon (EQ_Equipment.h includes this header, so the class is only declared here)

#endif // EQ_ITEM_H
