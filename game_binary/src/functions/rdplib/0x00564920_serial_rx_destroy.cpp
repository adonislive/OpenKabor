
// 0x00564920 serial_rx_destroy
#include <stdlib.h>  // free (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)

// 0x00564920
// label: one body for two kinds of caller object, each starting with a buffer pointer: serial_destroy 0x00563250 and
// serial_create 0x00563120 pass their serial_rx_t (head; rdp-main2's type), rdp_destroy_internal 0x0055ca10 its eventq_t's
// pqueue_t (array), cast; each frees that buffer and clears it.
void __cdecl serial_rx_destroy(serial_rx_t* ptr)
{
    char* p = ptr->head;
    if (p) {
        free(p);  // 0x005c7bed
        ptr->head = 0;
    }
}
#pragma optimize("", on)
