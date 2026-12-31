#include "rdplib.h"

// 0x1003ac20 rx_flush_input_buffers (the Mac client's name) -- frees the messages that have come but can't be handed over yet: the last one, those
// with parts missing, those out of order
void __cdecl rx_flush_input_buffers(connection_t* c)
{
    if (c->rx_fin_storage != 0) {
        fast_free(c->rx_fin_storage);
        c->rx_fin_storage = 0;
    }
    void* message;
    while ((message = list_remove_head(&c->rx_reassembly_pool)) != 0)
        fast_free(message);
    for (int stream = 0; stream < RDP_MAX_STREAMS; stream++) {
        while ((message = list_remove_head(&c->rx_sequencer[stream])) != 0)
            fast_free(message);
    }
}
