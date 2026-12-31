#include <stdlib.h>
#include <wchar.h>
#include "UI.h"
#include "Comms.h"

// 0x10002b00 -- asks the server for the new chat room, or for the guild's, if the dialog has all it needs
void __cdecl requestNewRoom(bool guild)
{
    if (guild)
        newRoomKind = CHATROOM_GUILD;   // 0x101eb40c
    else
        newRoomKind = privateRoomCheckbox->checked;   // 0x101eb40c, 0x1005e0e0
    if (checkNewRoomInput())
        sendNewRoomRequest(enteredRoomName, roomPassword);   // 0x1005e080, 0x10061aa4
}
