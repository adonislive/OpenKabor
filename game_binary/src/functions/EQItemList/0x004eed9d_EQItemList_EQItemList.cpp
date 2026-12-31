extern int g_0x007f949c; // g_pEQItemList (EQItemList.h), kept by address on purpose: this file defines its own struct EQItemList, which clashes with EQItemList.h (C2011, measured)
// 0x004eed9d EQItemList_EQItemList

extern "C" void strcpy(char* dst, const char* src);

struct EQItemList {
    EQItemList* prev;        // +0x00
    EQItemList* next;        // +0x04
    short field_8;           // +0x08
    char pad_a[2];           // +0x0a
    int field_c;             // +0x0c
    char pad_10[4];          // +0x10
    int field_14;            // +0x14
    char field_18;           // +0x18
    char field_19;           // +0x19
    char field_1a;           // +0x1a
    char field_1b;           // +0x1b
    short field_1c;          // +0x1c
    short field_1e;          // +0x1e
    short field_20;          // +0x20
    char slots[10][10];      // +0x22 (100 bytes)
    char pad_86[2];          // +0x86
    int field_88;            // +0x88
    float field_8c;          // +0x8c
    float field_90;          // +0x90
    float field_94;          // +0x94
    float field_98;          // +0x98
    char name[30];           // +0x9c (30 bytes, ends at 0xba)
    short slotIds[10];       // +0xba (20 bytes)
    char pad_ce[2];          // +0xce
    int field_d0;            // +0xd0
    int field_d4;            // +0xd4
    short field_d8;          // +0xd8
    char pad_da[2];          // +0xda
    int field_dc;            // +0xdc

    EQItemList();
};

// 0x004eed9d
EQItemList::EQItemList()
{
    EQItemList* head = (EQItemList*)g_0x007f949c;
    if (!head) {
        g_0x007f949c = (int)this;
        next = 0;
        prev = 0;
    } else {
        head->prev = this;
        next = (EQItemList*)g_0x007f949c;
        prev = 0;
        g_0x007f949c = (int)this;
    }
    field_98 = 0.0f;
    field_94 = 20.0f;
    field_90 = 0.0f;
    field_8c = 0.0f;
    strcpy(name, "SWORD_ACTORDEF");  // 0x00609ae8
    field_d0 |= -1;
    field_d8 |= -1;
    field_1c |= -1;
    field_8 = 0;
    int count = 10;
    field_c = 0;
    field_88 = 0;
    field_d4 = count;
    field_dc = 0;
    field_14 = 0;
    field_18 = 0;
    field_1a = 0;
    field_1e = 0;
    field_1b = 0;
    field_19 = 0;
    field_20 = 0;
    char* slotPtr = &slots[0][0];
    short* idPtr = slotIds;
    int i = count;
    do {
        *idPtr = -1;
        idPtr++;
        *slotPtr = 0;
        slotPtr += count;
    } while (--i);
}
