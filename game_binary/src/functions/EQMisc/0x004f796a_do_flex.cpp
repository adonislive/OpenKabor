
// 0x004f796a /flex


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_flex
// 0x004f796a
void do_flex(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(87, buffer, result); // 0x00532ddd
}
