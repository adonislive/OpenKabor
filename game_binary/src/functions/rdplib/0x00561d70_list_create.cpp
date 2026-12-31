#include "rdplib.h"   // rdplib declarations (real names, one header)
#include "EQMisc.h"

// 0x00561d70 list_create
#pragma optimize("t", on)
// 0x00561d70
void __cdecl list_create(list_t* list, unsigned int sorted, keycmp_f keycmp) {
    list->sorted = sorted; list->keycmp = keycmp;
}
#pragma optimize("", on)
