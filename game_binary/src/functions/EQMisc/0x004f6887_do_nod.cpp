
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_nod
// 0x004f6887
void do_nod(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(10, buffer, result); // 0x00532ddd
}
