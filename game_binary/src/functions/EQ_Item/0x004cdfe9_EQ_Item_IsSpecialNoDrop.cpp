// COMPILE_FLAGS: /O1 /Gy /GX
// Test: EQ_Item_IsSpecialNoDrop (0x004cdfe9) - 1114B target
// predicate: reads ID (short), returns bool.
// Structure: if(||-ranges in source order) return 1; switch(id){cases} return 0;

#include "EQ_Item.h"

// 0x004cdfe9 EQ_Item_IsSpecialNoDrop
// It returns bool, as MMOBUGS's list declares it (ours returned char).
bool EQ_Item::IsSpecialNoDrop()   // 0x004cdfe9
{
    short id = ID;
    if ((id >= 0x37fa && id <= 0x3805) ||
        (id >= 0x381d && id <= 0x382f) ||
        (id >= 0x4fd8 && id <= 0x500e) ||
        (id >= 0x502c && id <= 0x5040) ||
        (id >= 0x50a1 && id <= 0x50db) ||
        (id >= 0x6d8e && id <= 0x6d98) ||
        (id >= 0x2968 && id <= 0x2990) ||
        (id >= 0x681  && id <= 0x699)  ||
        (id >= 0x4812 && id <= 0x487f) ||
        (id >= 0x5dc0 && id <= 0x5dfc) ||
        (id >= 0xdac  && id <= 0xe0e)  ||
        (id >= 0x490e && id <= 0x4968) ||
        (id >= 0x499d && id <= 0x49ad) ||
        (id >= 0xffc  && id <= 0x1002) ||
        (id >= 0x1158 && id <= 0x115f) ||
        (id >= 0x11fe && id <= 0x120b) ||
        (id >= 0x7bd4 && id <= 0x7bd9) ||
        (id >= 0x7c6a && id <= 0x7cd8))
        return 1;

    switch (id) {
    case 0x437: case 0x4e7: case 0x4f6: case 0x61b: case 0x98e: case 0xa47: case 0xb43:
    case 0xe0f:
    case 0x11ee: case 0x11ef: case 0x11f0:
    case 0x11f2: case 0x11f3: case 0x11f4:
    case 0x12c1: case 0x12c2: case 0x12c3: case 0x12c4: case 0x12c5: case 0x12c6: case 0x12c7:
    case 0x159c:
    case 0x17b4:
    case 0x212f: case 0x2130:
    case 0x2426:
    case 0x2462:
    case 0x2706: case 0x2707:
    case 0x2773:
    case 0x299a: case 0x299b: case 0x299c:
    case 0x2a38:
    case 0x2a3a:
    case 0x2a42: case 0x2a43: case 0x2a44:
    case 0x2a49: case 0x2a4a:
    case 0x2a4c:
    case 0x2a57:
    case 0x2a6c:
    case 0x2a7c: case 0x2a7d:
    case 0x2a85: case 0x2a86: case 0x2a87:
    case 0x2a89: case 0x2a8a:
    case 0x2a99:
    case 0x2a9c: case 0x2a9d: case 0x2a9e:
    case 0x2b31: case 0x2b39: case 0x2b3f: case 0x2b44:
    case 0x2d98:
    case 0x30e0:
    case 0x42f2:
    case 0x4317:
    case 0x4588: case 0x45c3: case 0x45cd: case 0x45ec: case 0x4713: case 0x4bec:
    case 0x5194:
    case 0x56b6:
    case 0x5e02: case 0x5e03:
    case 0x61a3: case 0x61a4: case 0x61a5:
    case 0x6574:
    case 0x6a81:
    case 0x6d71: case 0x6d72: case 0x6d73:
    case 0x6d77:
    case 0x6d82:
    case 0x7261:
    case 0x7bd4: case 0x7bd5: case 0x7bd6:
    case 0x7c34:
    case 0x7c62:
    case 0x7c64: case 0x7c65: case 0x7c66:
    case 0x7cd8:
        return 1;
    }
    return 0;
}
