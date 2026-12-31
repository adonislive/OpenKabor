#include "EQPlayer.h"

// 0x004f4add /guildwar
// __cdecl command handler (Entity* self, char* commandString) -> void

#include <string.h>  // strcpy (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)

#include "CEverQuest.h"

class CEverQuest;

class EQPlayer;   // Mac / PPC parameter type of do_guildwar
// 0x004f4add
void do_guildwar(EQPlayer* self, char* commandString)
{
    char buffer[0x20];
    char* firstWord = g_pEverQuest->GrabFirstWord(commandString, buffer);
    int value = atoi(firstWord);  // 0x005c67f6

    if (value <= 0) value = 14;
    if (value > 14) value = 14;

    if (buffer[0] == 0) {
        if (g_pTarget != 0) {
            strcpy(buffer, g_pTarget->Name);  // 0x005c63c0
        }
    }

    g_pEverQuest->GuildWar(buffer, value);
}
