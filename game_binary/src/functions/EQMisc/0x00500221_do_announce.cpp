
// 0x00500221 /announce

extern "C" int __cdecl sprintf(char*, const char*, ...);

#include "CEverQuest.h"
extern "C" char strings_List[];   // 0x0060dde8 (the block; uses below at offsets into it)

class EQPlayer;   // Mac / PPC parameter type of do_announce
// 0x00500221
void do_announce(EQPlayer* unused, char* message)
{
    char buffer[0x400];
    if (message && *message) {
        sprintf(buffer, strings_List + 32, message);   // 0x0060de08
        g_pEverQuest->ChatServerMessage(buffer); // 0x00524de9
    } else {
        g_pEverQuest->ChatServerMessage(strings_List + 20); // 0x00524de9; 0x0060ddfc
    }
}
