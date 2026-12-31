#include "Comms.h"

// 0x1002cb20 -- sends a message that is only its number, SISAMSG_...
void __cdecl sendNetworkCommand(int command)
{
    connection_send(sisa_server, (const char *)&command, 2, 1, 1);   // 0x1028ccbc
}
