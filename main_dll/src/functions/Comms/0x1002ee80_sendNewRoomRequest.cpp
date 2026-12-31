#include <string.h>
#include "Comms.h"

// 0x1002ee80 -- asks the server for a new chat room; newRoomKind says of which kind
void __cdecl sendNewRoomRequest(const wchar_t *name, const wchar_t *password)
{
    wcscpy(newRoomName, name);   // 0x1022b5c4
    pack_begin(SISAMSG_CREATE_ROOM);
    pack_string(OutgoingConvert(name));
    pack_string(OutgoingConvert(password));
    pack_byte(newRoomKind);   // 0x101eb40c
    pack_byte(0);
    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
}
