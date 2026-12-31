#include "rdplib.h"

// 0x10036ef0 rdp_connection_mark_for_delete (the Mac client's name) -- the program has no more use for the connection: it is freed as soon as nobody
// else has it
void __cdecl rdp_connection_mark_for_delete(rdp_t* rdp, connection_t* c)
{
    connhash_subref(&rdp->addr_map, c);
}
