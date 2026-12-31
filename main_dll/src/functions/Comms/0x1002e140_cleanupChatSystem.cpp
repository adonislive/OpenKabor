#include <wchar.h>
#include "ChatList.h"
#include "Comms.h"

// 0x1002e140 -- leaves the chat room and frees both lists
void __cdecl cleanupChatSystem()
{
    if (wcslen(currentRoom) != 0) {   // 0x1022c8c8
        pack_begin(SISAMSG_LEAVE_ROOM);
        pack_string(OutgoingConvert(currentRoom));   // 0x1022c8c8
        connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
    }
    if (chatPeople != 0) {   // 0x1028cd70
        delete chatPeople;   // 0x1028cd70
        chatPeople = 0;   // 0x1028cd70
    }
    if (chatRooms != 0) {   // 0x1028cd6c
        delete chatRooms;   // 0x1028cd6c
        chatRooms = 0;   // 0x1028cd6c
    }
}
