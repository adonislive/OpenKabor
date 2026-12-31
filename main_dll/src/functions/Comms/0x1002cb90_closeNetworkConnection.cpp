#include "Comms.h"

// 0x1002cb90 -- closes the connection; tells the server first, if it knows us
void __cdecl closeNetworkConnection()
{
    if (sisa_logged_into_server) {   // 0x1028ccc0
        int command = SISAMSG_CLOSE;
        connection_send(sisa_server, (const char *)&command, 2, 1, 1);   // 0x1028ccbc
    }
    if (sisa_server != 0) {   // 0x1028ccbc
        connection_close(sisa_server, 10000, 0, 0);   // 0x1028ccbc
        sisa_server = 0;   // 0x1028ccbc
    }
    sisa_logged_into_server = false;   // 0x1028ccc0
}
