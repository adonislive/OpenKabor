#include <wchar.h>
#include "Comms.h"

// 0x1002d300 -- sends the password for passwordRoomName, unless we are in that room already. Always returns true
bool __cdecl sendRoomPassword(const wchar_t *password)
{
    if (wcsicmp(passwordRoomName, currentRoom) != 0) {   // 0x1022b648, 0x1022c8c8
        pack_begin(SISAMSG_ROOM_PASSWORD);
        pack_string(OutgoingConvert(passwordRoomName));   // 0x1022b648
        pack_string(OutgoingConvert(password));
        connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
    }
    return true;
}
