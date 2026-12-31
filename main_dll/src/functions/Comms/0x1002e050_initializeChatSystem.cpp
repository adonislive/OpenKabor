#include <wchar.h>
#include "ChatList.h"
#include "Comms.h"

// the same as sendNetworkCommand, but inline: the bytes need it
static inline void sendCommand(int command)
{
    connection_send(sisa_server, (const char *)&command, 2, 1, 1);   // 0x1028ccbc
}

// 0x1002e050 -- makes the lists of rooms and people, tells the server that the chat begins and asks for the rooms
void __cdecl initializeChatSystem()
{
    chatRooms = new ChatList;   // 0x1028cd6c
    chatPeople = new ChatList;   // 0x1028cd70
    wcscpy(roomToEnter, emptyWideText);   // 0x1022b7c4, 0x1005e12c
    wcscpy(currentRoom, emptyWideText);   // 0x1022c8c8, 0x1005e12c
    sendCommand(SISAMSG_CHAT_WELCOME);
    sendCommand(SISAMSG_LIST_ROOMS);
}
