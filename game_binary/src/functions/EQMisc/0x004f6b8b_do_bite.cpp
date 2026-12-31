
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_bite
// 0x004f6b8b
void do_bite(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(0x14, buffer, result); // 0x00532ddd
}
