#include "EQPlayer.h"

// 0x004f4b3d do_guildpeace
// Mac __Z13do_guildpeaceP8EQPlayerPc, PPC do_guildpeace__FP8EQPlayerPc; the old label was _guildpeace (the slash command).
#include <string.h>  // strcpy (the real C runtime header)

#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_guildpeace
// 0x004f4b3d
void do_guildpeace(EQPlayer* unused, char* targetGuildName)
{
    if (!*targetGuildName) {
        EQPlayer* ptr = g_pTarget;
        if (ptr) {
            strcpy(targetGuildName, ptr->Name);  // 0x005c63c0
        }
    }
    g_pEverQuest->GuildPeace(targetGuildName); // 0x00530b05
}
