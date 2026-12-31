
// 0x005001dc /list

extern "C" int __cdecl sprintf(char*, const char*, ...);

#include "CEverQuest.h"
extern "C" char strings_List[];   // 0x0060dde8

class EQPlayer;   // Mac / PPC parameter type of do_list
// 0x005001dc
void do_list(EQPlayer* unused, char* list_parameter)
{
    char buffer[0x400];
    if (list_parameter && *list_parameter) {
        sprintf(buffer, strings_List + 8, list_parameter);   // 0x0060ddf0
        g_pEverQuest->ChatServerMessage(buffer); // 0x00524de9
    } else {
        g_pEverQuest->ChatServerMessage(strings_List); // 0x00524de9; 0x0060dde8
    }
}
