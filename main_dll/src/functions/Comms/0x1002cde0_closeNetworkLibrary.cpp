#include "Comms.h"

// 0x1002cde0 -- closes the connection and stops the network library
void __cdecl closeNetworkLibrary()
{
    if (sisa_comms_open) {   // 0x1028cd78
        closeNetworkConnection();
        rdp_destroy(sisa_rdp, 1);   // 0x1022c948
        sisa_rdp_alive = false;   // 0x1028ccb8
        fast_malloc_destroy();
        sisa_comms_open = false;   // 0x1028cd78
    }
}
