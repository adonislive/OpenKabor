#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "EQMisc.h"

// 0x00561d50 list_init
void __cdecl list_init(list_t* list) {
    int zero = 0;
    list->head = (rdp_link_t*)zero;
    list->tail = (rdp_link_t*)zero;
    list->size = zero;
    list->sorted = zero;
    list->keycmp = (keycmp_f)zero;   // cast kept on purpose (measured): without it the value does not convert to this type (C2440)
}
