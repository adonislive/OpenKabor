
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_cry
// 0x004f6714
void do_cry(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(3, buffer, result); // 0x00532ddd
}
