// 0x00562b80 rx_assemble
// __cdecl, callee-saved EBX/EBP/ESI/EDI (EBP is general reg, FPO)
// EDI=h  EBP=c  ESI=message  EBX=is_new_message; a fragment is found in rx_reassembly_pool by its fragid

// list_find_link_by_key 0x00561f40 (rdplib.h)
// fast_malloc 0x005611b0 (rdplib.h)
// msg_arrival_init 0x00561410 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// msg_arrival_assemble 0x00561460 (rdplib.h)
// list_remove_by_link 0x00561f80 (rdplib.h)
// list_insert 0x00561e50 (rdplib.h)

#pragma optimize("t", on)
// 0x00562b80
msg_arrival_t* __cdecl rx_assemble(connection_t* c, rdp_header_t* h, char* packet_data)
{
    unsigned int message_size = h->data_size;
    int* message;
    int is_new_message;

    if (((short)h->options & 0x800) != 0) {   // RDP_FLAG_FRAGMENT
        rdp_link_t* node_entry = list_find_link_by_key((list_t*)&c->rx_reassembly_pool, &h->fragid);   // 0x00561f40
        if (node_entry != 0)
            message = (int*)node_entry->item;
        else
            message = 0;
        message_size = (unsigned int)h->frag_total << 9;
    } else {
        message = 0;
    }
    if (message == 0) {
        message = (int*)fast_malloc(message_size + sizeof(msg_arrival_t));   // 0x005611b0
        msg_arrival_init((msg_arrival_t*)(message), h->fragid);   // 0x00561410
        is_new_message = 1;
    } else {
        is_new_message = 0;
    }

    if (message != 0) {
        if (msg_arrival_assemble((msg_arrival_t*)(message), c, h, packet_data) != 0) {   // 0x00561460
            if (!is_new_message) {
                message = ((int*)list_remove_by_link(&c->rx_reassembly_pool.list, (rdp_link_t*)(message)));
                return (msg_arrival_t*)message;
            }
        } else {
            if (is_new_message)
                list_insert(&c->rx_reassembly_pool.list, (rdp_link_t*)(message));
            return 0;
        }
    }
    return (msg_arrival_t*)message;
}
