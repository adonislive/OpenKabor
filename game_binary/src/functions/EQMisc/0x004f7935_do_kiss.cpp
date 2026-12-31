
// 0x004f7935 /kiss


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_kiss
// 0x004f7935
void do_kiss(EQPlayer* unused, char* input_text)
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(input_text, buffer); // 0x00545aae
    g_pEverQuest->send_social(86, buffer, result); // 0x00532ddd
}
