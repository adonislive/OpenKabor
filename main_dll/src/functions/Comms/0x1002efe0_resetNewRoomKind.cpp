#include "Comms.h"

// 0x1002efe0 -- the next new chat room is an open one, until its dialog says otherwise
void __cdecl resetNewRoomKind()
{
    newRoomKind = CHATROOM_OPEN;   // 0x101eb40c
}
