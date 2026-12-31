#include <stdlib.h>
#include "rdplib.h"

// 0x1003ab50 rx_destroy (the Mac client's name) -- frees the messages that are still kept and the traceroute. Mistake of the DLL: rx_connect_trace
// isn't freed
void __cdecl rx_destroy(connection_t* c)
{
    void* message;
    if (c->rx_fin_storage) {
        fast_free(c->rx_fin_storage);
        c->rx_fin_storage = 0;
    }
    while ((message = list_remove_head(&c->rx_reassembly_pool)) != 0) {
        fast_free(message);
    }
    int stream;
    for (stream = 0; stream < RDP_MAX_STREAMS; stream++) {
        while ((message = list_remove_head(&c->rx_sequencer[stream])) != 0) {
            fast_free(message);
        }
    }
    list_destroy(&c->rx_reassembly_pool);
    for (stream = 0; stream < RDP_MAX_STREAMS; stream++)
        list_destroy(&c->rx_sequencer[stream]);
    if (c->trace_probes) {
        free(c->trace_probes);
        c->trace_probes = 0;
    }
}
