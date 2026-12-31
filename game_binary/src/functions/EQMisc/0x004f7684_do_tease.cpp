
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_tease
// 0x004f7684
void do_tease(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(0x49, buffer, result); // 0x00532ddd
}
