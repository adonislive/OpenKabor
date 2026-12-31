#include "Comms.h"

// 0x1002cb60 -- true when there is a connection to a server
bool __cdecl hasActiveConnection()
{
    if (sisa_server != 0)   // 0x1028ccbc
        return true;
    return false;
}
