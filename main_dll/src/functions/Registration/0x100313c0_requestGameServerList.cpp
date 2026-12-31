#include "Registration.h"
#include "ServerList.h"

// 0x100313c0 -- asks for the server list; count is how many servers the client has already
void __cdecl requestGameServerList(int count)
{
    pack_begin(SISAMSG_LIST_EQSERVERS);
    pack_long(count);
    if (testServer)   // 0x101e8598; the bytes need two calls
        pack_byte(1);
    else
        pack_byte(0);
    sendPackedMessage();
}
