
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_congratulate
// 0x004f6e71
void do_congratulate(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(0x22, buffer, result); // 0x00532ddd
}
