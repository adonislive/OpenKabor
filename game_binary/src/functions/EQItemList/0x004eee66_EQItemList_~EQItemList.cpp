extern int g_0x007f949c; // g_pEQItemList (EQItemList.h), kept by address on purpose: this file defines its own struct EQItemList, which clashes with EQItemList.h (C2011, measured)
#include "CDisplay.h"

// 0x004eee66 EQItemList::~EQItemList


struct EQItemList {
    EQItemList* prev;
    EQItemList* next;
    int f08, f0c, f10;
    int f14;
    int f18;
    int f1c, f20, f24, f28, f2c;
    int f30;
    int f34;
    float f38, f3c, f40, f44, f48, f4c;
    char f50[16];

    ~EQItemList();
};

EQItemList::~EQItemList()
{
    EQItemList* p = prev;
    if (p != 0) {
        if (next != 0) {
            p->next = next;
            next->prev = prev;
            goto cleanup;
        }
    }
    if (prev == 0) {
        if (next != 0) {
            next->prev = 0;
            g_0x007f949c = (int)next;
            goto cleanup;
        }
    }
    if (next == 0 && p != 0) {
        p->next = 0;
    } else {
        next = 0;
        prev = 0;
        g_0x007f949c = 0;
    }
cleanup:
    if (f14 != 0) {
        g_pDisplay->DeleteActor(f14);
    }
}
