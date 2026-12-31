// 0x004dbc0f EQEffect::~EQEffect
#include "CDisplay.h"
class EQEffect; extern "C" EQEffect* g_0x007f94b4;   // g_pEffectList (EQEffect.h), kept by address on purpose: this file defines its own class EQEffect, which clashes with EQEffect.h (C2011, measured); pinstEQEffect (list head)


struct EQEffect {
    char pad0[0x50];
    EQEffect* prev;   // 0x50
    EQEffect* next;   // 0x54
    char pad1[8];     // 0x58..0x5f
    int f60;          // 0x60 actor
    int f64;          // 0x64 light

    ~EQEffect();
};

EQEffect::~EQEffect()
{
    EQEffect* p = prev;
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
            g_0x007f94b4 = next;
            goto cleanup;
        }
    }
    if (next == 0 && p != 0) {
        p->next = 0;
    } else {
        next = 0;
        prev = 0;
        g_0x007f94b4 = 0;
    }
cleanup:
    if (f64 != 0) {
        g_pDisplay->DeleteLight(f64);
    }
    if (f60 != 0) {
        g_pDisplay->DeleteActor(f60);
    }
}
