
// 0x004f6aec /apologize


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_apologize
// 0x004f6aec
void do_apologize(EQPlayer* unused1, char* inputText)
{
    char entityBuffer[0x840];
    char* remainingText;

    remainingText = g_pEverQuest->GrabFirstWord(inputText, entityBuffer); // 0x00545aae
    g_pEverQuest->send_social(0x11, entityBuffer, remainingText); // 0x00532ddd
}
