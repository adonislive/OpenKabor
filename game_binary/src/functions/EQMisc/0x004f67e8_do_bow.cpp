
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_bow
// 0x004f67e8
void do_bow(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(7, buffer, result); // 0x00532ddd
}
