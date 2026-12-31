#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_PC.h"

// 0x004f4a7a /charinfo
// __cdecl, shows character info in chat


#include "EQWorldData.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

class EQPlayer;   // Mac / PPC parameter type of do_charinfo
// 0x004f4a7a
void do_charinfo(EQPlayer*, char*)
{
    char zoneName[0x50];
    char buffer[0x400];

    EQ_PC* player = g_pCharInfo;
    if (player == 0)
        return;
    EQWorldData* world = g_pEQWorldData;
    if (world == 0)
        return;

    world->GetFullZoneName(player->BindZoneId[0], zoneName); // 0x00523e49

    build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_ARE_CURRENTLY_BOUND_IN), (char*)(zoneName), 0, 0, 0, 0, 0, 0, 0, 0);

    g_pEverQuest->dsp_chat(buffer); // 0x005380fd
}
