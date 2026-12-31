#include "Comms.h"

// 0x1002f530 -- asks to move the characters from the last server to this one, given by its number. The third number is always -1
void __cdecl requestCharacterTransfer(int server)
{
    pack_begin(SISAMSG_TRANSFER);
    pack_long(lastServer);   // 0x1028cd90
    pack_long(server);
    pack_long(-1);
    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
}
