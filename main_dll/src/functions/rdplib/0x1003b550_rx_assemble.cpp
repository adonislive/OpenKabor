#include "rdplib.h"

// 0x1003b550 rx_assemble (the Mac client's name) -- puts a packet's data into its message. Returns the message when it is complete, otherwise 0.
// Mistake of the DLL: msg_arrival_init writes to a new message before it is tested whether there was memory for it
msg_arrival_t* __cdecl rx_assemble(connection_t* c, rdp_header_t* header, char* packet_data)
{
    unsigned int message_size = header->data_size;
    msg_arrival_t* message;
    int is_new_message;
    if (((short)header->options & RDP_FLAG_FRAGMENT) != 0) {
        message = (msg_arrival_t*)list_find_link_by_key(&c->rx_reassembly_pool, &header->fragid);
        message_size = header->frag_total * RDP_PART_SIZE;
    } else {
        message = 0;
    }
    if (message == 0) {
        message = (msg_arrival_t*)fast_malloc(message_size + sizeof(msg_arrival_t));
        msg_arrival_init(message, header->fragid);
        is_new_message = 1;
    } else {
        is_new_message = 0;
    }
    if (message != 0) {
        if (msg_arrival_assemble(message, c, header, packet_data) != 0) {
            if (!is_new_message) {
                return (msg_arrival_t*)list_remove_by_link(&c->rx_reassembly_pool, message);
            }
        } else {
            if (is_new_message)
                list_insert(&c->rx_reassembly_pool, message);
            return 0;
        }
    }
    return message;
}
