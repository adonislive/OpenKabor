
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_cackle
// 0x004f6d9d
void do_cackle(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(0x1e, buffer, result); // 0x00532ddd
}
