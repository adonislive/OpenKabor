
// 0x004f4b68 do_guildinvite
// Mac __Z14do_guildinviteP8EQPlayerPc, PPC do_guildinvite__FP8EQPlayerPc; the old label was _guildinvite (the slash command).

#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_guildinvite
// 0x004f4b68
void do_guildinvite(EQPlayer* unused, char* commandString)
{
    char buffer[64];
    buffer[0] = 0;
    char* result = g_pEverQuest->GrabFirstWord(commandString, buffer); // 0x00545aae
    g_pEverQuest->GuildInvite(buffer, result); // 0x0052edc0
}
