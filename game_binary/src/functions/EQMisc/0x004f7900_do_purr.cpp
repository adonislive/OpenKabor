
// 0x004f7900 /purr


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_purr
// 0x004f7900
void do_purr(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(85, buffer, result); // 0x00532ddd
}
