
// 0x00562250 rx_flush_input_buffers
// fast_free 0x005613b0 (rdplib.h)
// list_remove_head 0x00561e10 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00562250
void __cdecl rx_flush_input_buffers(connection_t* c)
{
    void* p = c->rx_fin_storage;
    if (p != 0) {
        fast_free(p);
        c->rx_fin_storage = 0;
    }
    void* list = &c->rx_reassembly_pool;
    void* item;
    while ((item = list_remove_head((list_t*)(list))) != 0)   // 0x00561e10
        fast_free(item);
    sequencer_t* arr = c->rx_sequencer;
    int n = 0x14;
    do {
        void* it;
        while ((it = list_remove_head((list_t*)(arr))) != 0)   // 0x00561e10
            fast_free(it);
        arr++;
        n--;
    } while (n != 0);
}
#pragma optimize("", on)
