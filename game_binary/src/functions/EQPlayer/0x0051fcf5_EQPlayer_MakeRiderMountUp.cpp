#include <string.h>  // strlen, strstr (the real C runtime header)
// 0x0051fcf5 EQPlayer_MakeRiderMountUp
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
extern "C" class EQPlayer* GetPlayerFromName(const char*);   // 0x005081db

#include "EQPlayer.h"
#include "EQMisc.h"   // strncpy_terminated 0x004ef43b
#include "EQPMInfo.h"
void EQPlayer::MakeRiderMountUp()   // 0x0051fcf5
{
    char riderName[64];
    if (Type == 1) {
        if (IsHorse()) { // 0x0051fce6
            EQPMInfo* actorInfo = ActorInfo;
            if (actorInfo) {
                if ((int)(actorInfo)->Rider == 0) {
                    if (actorInfo->ActorInstance != 0) {
                        char *name = Name;
                        int len = strlen(name);  // 0x005c69d0
                        if (len >= 9) {
                            EQTRACE((int)"EQPlayer::MakeRiderMountUp()\n");   // 0x00402314; 0x006103f0
                            char *suffix = strstr(name, "`s_Mount");  // 0x005c7100; 0x006103e4
                            if (suffix) {
                                strncpy_terminated(riderName, name, len - 10);   // 0x004ef43b
                                EQPlayer* player = GetPlayerFromName(riderName);   // 0x005081db
                                if (player) {
                                    player->MountEQPlayer(this); // 0x0051fd83
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
