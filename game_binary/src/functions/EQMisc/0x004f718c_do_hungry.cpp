
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_hungry
// 0x004f718c
void do_hungry(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(0x31, buffer, result); // 0x00532ddd
}
