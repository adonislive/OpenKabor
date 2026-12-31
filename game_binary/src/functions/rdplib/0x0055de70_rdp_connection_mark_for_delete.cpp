
// 0x0055de70 rdp_connection_mark_for_delete
// connhash_subref 0x00561c20 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x0055de70
void __cdecl rdp_connection_mark_for_delete(rdp_t* rdp, connection_t* c) {
    connhash_subref(&rdp->addr_map, c);   // 0x00561c20
}
#pragma optimize("", on)
