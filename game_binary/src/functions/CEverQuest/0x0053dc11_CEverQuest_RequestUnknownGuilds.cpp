#include "EQPlayer.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"

#include <string.h>  // memset (the real C runtime header)
extern "C" {

    void __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a
    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
}
int FindGuildIndex(int guildId);   // definer's C++ declaration; 0x0054c5d5


// 0x0053dc11 CEverQuest_RequestUnknownGuilds (PPC, in this slot; Mac has no such name; our earlier name
// msg_eq_netplayer_missingGuilds): it asks the server (OP_GetGuildsList) for each guild id a spawn has that the client doesn't know
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "CEverQuest.h"
extern "C" char strings_InitWorldDone[];   // 0x00612e1c (the block; uses below at offsets into it)
void CEverQuest::RequestUnknownGuilds()   // 0x0053dc11
{
    int missingGuildFlags[512];
    memset(missingGuildFlags, 0, 0x800);  // 0x005c6810
    EQPlayer* entity = g_pEntityList;
    while (entity) {
        if ((char)(entity)->Type == 0) {
            short guildId = entity->GuildId;
            if (guildId != -1 && guildId < 0x200) {
                int idx = FindGuildIndex((int)guildId);   // 0x0054c5d5
                if (idx == -1) {
                    missingGuildFlags[entity->GuildId] = 1;
                }
            }
        }
        entity = entity->Next;
    }
    int i = 0;
    int *ptr = missingGuildFlags;
    do {
        if (*ptr == 1) {
            int gid = i;
            send_message((int)&g_world, OP_GetGuildsList, (char *)&gid, 4, 1);   // 0x0054e51a
            EQTRACE(strings_InitWorldDone + 980, i);   // 0x00402314; 0x006131f0
        }
        i++;
        ptr++;
    } while (i < 0x200);
}
