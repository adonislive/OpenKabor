
// 0x004f8367 /tell
// cdecl, 2 params (same as emotes but calls send_tell)
#include "CEverQuest.h"

extern "C" void __cdecl do_tell(EQPlayer* unused, char* messageText)   // 0x004f8367
{
    char buffer[0x840];
    char* result = g_pEverQuest->GrabFirstWord(messageText, buffer); // 0x00545aae
    g_pEverQuest->send_tell(buffer, result); // 0x005367fb
}
