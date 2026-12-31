#include <wchar.h>
#include "ChatList.h"
#include "Comms.h"

// 0x1002d260 -- asks the server to let us into the chat room at this place in the list, unless we are in it
void __cdecl enterChatRoom(int index)
{
    wchar_t name[64];

    if (index >= 0 && index < chatRooms->count) {   // 0x1028cd6c
        wcscpy(name, chatRooms->names[(short)index]);   // 0x1028cd6c; the bytes need the cast
        if (name != 0 && wcsicmp(name, currentRoom) != 0) {   // 0x1022c8c8; name is never 0, but the bytes have the test
            pack_begin(SISAMSG_ENTER_ROOM);
            pack_byte(0);
            pack_string(OutgoingConvert(name));
            connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
        }
    }
}
