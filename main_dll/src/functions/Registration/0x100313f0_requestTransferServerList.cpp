#include "Registration.h"
#include "ServerList.h"

// 0x100313f0 -- the same as 0x100313c0 for the character transfer screen's server list
void __cdecl requestTransferServerList(int count)
{
    pack_begin(SISAMSG_LIST_TRANSFER_SERVERS);
    pack_long(count);
    if (testServer)   // 0x101e8598; the bytes need two calls
        pack_byte(1);
    else
        pack_byte(0);
    sendPackedMessage();
}
