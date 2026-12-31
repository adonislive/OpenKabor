#include "Comms.h"

// 0x1002ef40 SisaRequestPlayGame (the Mac client's name) -- asks to play on the chosen server; the password for the game goes along
void __cdecl SisaRequestPlayGame()
{
    pack_begin(SISAMSG_PLAY_GAME);
    pack_string(OutgoingConvert(eq_server_selected));   // 0x1007fc28
    pack_string(OutgoingConvert(sisa_eqpassword));   // 0x1022b73c
    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
}
