
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_sigh
// 0x004f7546
void do_sigh(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(0x43, buffer, result); // 0x00532ddd
}
