#include "EQPlayer.h"
// 0x005081db GetPlayerFromName (MMOBUGS EQPlayer__GetPlayerFromName 0x5081DB, eqgame.h:293, a static EQPlayer member there; Mac and PPC EQPlayer::get_player(const char*); our earlier name get_player)
// A C function here, with MMOBUGS's types: as MMOBUGS's static member (EQClasses.h:5645) the build read 0 of 4: the new member in EQPlayer.h renumbers MainThread 0x005589d1's $T scope table (_g_0x005e8fe8 drops) and grows CDisplay::MovePlayer 0x00504765 by 8 bytes, as passes 29 and 39 measured.
#include <string.h>  // _stricmp (the real C runtime header)


extern "C" EQPlayer* GetPlayerFromName(const char* playerName)   // 0x005081db
{
    if (*playerName != 0) {
        EQPlayer* cur = g_pEntityList;   // the spawn list
        while (cur) {
            if (_stricmp(cur->Name, playerName) == 0)  // 0x005ca3d0
                return cur;
            cur = cur->Next;
        }
    }
    return 0;
}
