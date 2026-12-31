
// 0x004f72ca /moan


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_moan
// 0x004f72ca
void do_moan(EQPlayer* unused_param, char* input_text)
{
    char entity_buffer[0x840];
    char* remaining_text;

    remaining_text = (char*)g_pEverQuest->GrabFirstWord(input_text, entity_buffer); // 0x00545aae
    g_pEverQuest->send_social(0x37, entity_buffer, remaining_text); // 0x00532ddd
}
