
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_applaud
// 0x004f6b21
void do_applaud(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(0x12, buffer, result); // 0x00532ddd
}
