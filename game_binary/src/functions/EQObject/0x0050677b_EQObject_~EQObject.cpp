
// 0x0050677b EQObject::~EQObject
// Mac __ZN8EQObjectD1Ev, PPC __dt__8EQObjectFv, MMOBUGS the same; ours was EQObject::Destroy, and the file name
// EQObject__EQObject.
// The same form as EQItemList::~EQItemList 0x004eee66 and EQMoneyList::~EQMoneyList 0x005039c6.

#include "CDisplay.h"
struct EQObject {
    char type;
    char pad_01[3];
    EQObject* prev;
    EQObject* next;
    char pad_0c[0x48];
    int actor;

    ~EQObject();   // 0x0050677b
};

extern "C" EQObject* g_0x007f94ac;   // g_pObjectList (EQObject.h), kept by address on purpose: this file defines its own struct EQObject, which clashes with EQObject.h (C2011, measured)

EQObject::~EQObject()   // 0x0050677b
{
    if (type != (char)0xff) {
        EQObject* p = prev;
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
                g_0x007f94ac = next;
                goto cleanup;
            }
        }
        if (next == 0 && p != 0) {
            p->next = 0;
        } else {
            next = 0;
            prev = 0;
            g_0x007f94ac = 0;
        }
    }
cleanup:
    if (actor != 0) {
        g_pDisplay->DeleteActor(actor); // 0x004b0507
    }
}
