// 0x00524560 msg_teleport_index (Mac: msg_teleport_index(connection_t*, unsigned int, char*, unsigned int)): the zone points
// message (0x40B4): fills teleport_table and num_tp_coords. Was an address placeholder (named from Mac's function, which
// does the same: it reads the count, refuses 0 and below and 0x80 and up, and copies the 24-byte records from +4).

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

#include "EQMisc.h"   // tp_coords, teleport_table, num_tp_coords
#include "Packets.h"   // tpList, message 0x40B4 (needs EQMisc.h first)

struct connection_t;   // rdplib.h
void __cdecl msg_teleport_index(connection_t* conn, unsigned int opcode, char* data, unsigned int len)   // 0x00524560
{
    // data is the zone points message (0x40B4): Packets.h's tpList
    short n = ((tpList*)data)->count;
    if (n <= 0) return;
    if (n >= 0x80) return;
    int count = (int)n;
    num_tp_coords = count;
    if (count <= 0) return;

    struct { tp_coords* src; tp_coords* dst; } pair;
    pair.dst = teleport_table;
    pair.src = ((tpList*)data)->points;   // the message's entries
    do {
        memcpy(pair.dst, pair.src, 24);
        pair.src++;
        pair.dst++;
    } while (--count != 0);
}
