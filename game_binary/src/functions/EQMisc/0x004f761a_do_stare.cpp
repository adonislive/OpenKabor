
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_stare
// 0x004f761a
void do_stare(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(0x47, buffer, result); // 0x00532ddd
}
