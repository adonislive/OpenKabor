// 0x00561b30 connhash_hash
// connhash.c -- sockaddr hash index for the connection hash table.
// Caller (connhash_insert 0x00561bc0) declares `int` and masks (& 0xFFFF);
// the upper bits ship dirty. The 16-bit movsx/xor case bodies + dirty `and eax,edx`
// require a narrow (ushort) accumulator, but the default must emit a 32-bit `33 c0`.
// Source shape: an uninitialized `result` assigned in every case and `default: result = 0;` with a single
// `return result;` makes the default zero a non-foldable phi-TN -> committed `xor eax,eax` (33 c0, full 32-bit)
// even though the return type is 16-bit. A foldable `return 0;` would emit `66 33 c0` (xor ax,ax). The
// uninitialized declaration keeps `result` out of EAX during the dispatch, so the selector keeps EAX.
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00561b30
unsigned short __cdecl connhash_hash(connhash_t* hashTable, char* addressData)   // the address stays char*: PPC's and rdp-main2's sockaddr* needs a type in rdplib.h, and that alone builds 0 of 4
{
    connhash_t* connHash = hashTable;
    sockaddr_ipx* ipx = (sockaddr_ipx*)addressData;
    unsigned short result;
    switch ((unsigned short)ipx->sa_family) {
    case 2: {
        // label: an IPv4 address (sockaddr_in: the port at +2, the address at +4); rdplib.h keeps addresses as addr16
        // and defines no sockaddr_in (no <winsock.h>), so these two reads stay offsets.
        unsigned int ip = *(unsigned int*)(addressData + 4);
        unsigned short hash = (unsigned short)((ip >> 24) ^ (ip >> 12));
        hash ^= *(unsigned short*)(addressData + 2);
        hash ^= *(unsigned short*)(addressData + 4);
        unsigned short mask = connHash->table_size - 1;
        hash &= mask;
        result = hash;
        break;
    }
    case 6: {
        short hash = (signed char)ipx->sa_nodenum[5];
        hash += (signed char)ipx->sa_nodenum[4];
        hash += (signed char)ipx->sa_nodenum[3];
        hash += (signed char)ipx->sa_nodenum[2];
        hash += (signed char)ipx->sa_nodenum[1];
        hash += (signed char)ipx->sa_nodenum[0];
        hash += (signed char)ipx->sa_netnum[3];
        hash += (signed char)ipx->sa_netnum[2];
        hash += (signed char)ipx->sa_netnum[1];
        hash += (signed char)ipx->sa_netnum[0];
        hash += (short)ipx->sa_socket;
        unsigned short mask = connHash->table_size - 1;
        hash &= mask;
        result = hash;
        break;
    }
    default:
        result = 0;
        break;
    }
    return result;
}
