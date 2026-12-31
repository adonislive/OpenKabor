// 0x00562180 rx_destroy
#include <stdlib.h>  // free (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// fast_free 0x005613b0 (rdplib.h)
// list_remove_head 0x00561e10 (rdplib.h)
void __cdecl list_destroy(int);   // the definer's declaration (0x005aac00, CXMLDataManager::IndexAll's file, where rdplib's list_destroy is folded)
typedef void (__cdecl *NoOpFn)(void*);

#pragma optimize("gty", on)
// 0x00562180
void __cdecl rx_destroy(connection_t* c) {
    void* item;
    if (c->rx_fin_storage) {
        fast_free(c->rx_fin_storage);
        c->rx_fin_storage = 0;
    }
    arrival_fragid_t* list = &c->rx_reassembly_pool;
    while (item = list_remove_head((list_t*)list)) {   // 0x00561e10
        fast_free(item);
    }
    sequencer_t* p = c->rx_sequencer;
    int i = 20;
    do {
        while (item = list_remove_head((list_t*)p)) {   // 0x00561e10
            fast_free(item);
        }
        p++;
    } while (--i);
    ((NoOpFn)list_destroy)(list);   // list_destroy (0x005aac00: an empty function); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    p = c->rx_sequencer;
    i = 20;
    do {
        ((NoOpFn)list_destroy)(p);   // 0x005aac00; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        p++;
    } while (--i);
    if (c->trace_probes) {
        free(c->trace_probes);  // 0x005c7bed
        c->trace_probes = 0;
    }
}
#pragma optimize("", on)
