
#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_smack
// 0x004f782c
void do_smack(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(0x51, buffer, result); // 0x00532ddd
}
