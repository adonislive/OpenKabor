#include "Comms.h"

// 0x1002ef90 SisaIsPlayerInGame (the Mac client's name) -- asks whether the account is still in the game on the chosen server
void __cdecl SisaIsPlayerInGame()
{
    pack_begin(SISAMSG_PLAYER_IN_GAME);
    pack_string(OutgoingConvert(eq_server_selected));   // 0x1007fc28
    pack_string(OutgoingConvert(sisa_eqpassword));   // 0x1022b73c
    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
}
