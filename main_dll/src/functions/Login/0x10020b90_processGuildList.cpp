#include "Login.h"

// 0x10020b90 -- takes the list of guilds from the server's message SISAMSG_LIST_GUILDS, up to 1000; an empty date ends it. Mistake of the DLL: a date of
// 0xc bytes or more, or a name of 0x40, gets no end 0
void __cdecl processGuildList(void *message)
{
    int i;

    guildCount = 0;   // 0x1007f714
    unpack_begin(message);
    for (i = 0; i < 1000; i++) {
        strncpy(guildRows[i].date, unpack_string(), 0xc);   // 0x10069f28
        if (strlen(guildRows[i].date) == 0)   // 0x10069f28
            break;
        guildRows[i].status = unpack_long();   // 0x10069f28
        strncpy(guildRows[i].name, unpack_string(), 0x40);   // 0x10069f28
        guildCount++;   // 0x1007f714
    }
}
