#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x00485464 EQ_Main_DoTrackFilter  __fastcall, ECX = trackingWindowPtr

extern "C" char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h)

#include "EQ_Main.h"
#include "EQMisc.h"   // g_GroupLeader
void EQ_Main::DoTrackFilter()   // 0x00485464
{
    int i = 0;
    int remaining = 1000;
    do {
        if (TrackList[i].Entity != 0) {
            TrackList[i].Flags = 0;
            int flag = 0;
            int playerLevel = 1;
            if (g_pCharInfo != 0)
                playerLevel = g_pCharInfo->Level;
            int targetLevel = TrackList[i].Entity->Level;
            int levelDifference = targetLevel - playerLevel;
            int levelThreshold = playerLevel * 3 / 4;
            if (levelThreshold > targetLevel && levelDifference < -3) {
                TrackList[i].Flags = 0x100;
                int level = TrackList[i].Entity->Level;
                int value = level - levelThreshold;
                int base = level * level * 100;
                if (playerLevel < 0x37) value += -1;
                if (playerLevel < 0x29) value += -1;
                if (playerLevel < 0x1f) value += -1;
                if (value == -4 || value == -5)
                    value = base * -80 / 100;
                else
                    value = base / 5 * value;
                if (0 < base + value && playerLevel >= 8)
                    TrackList[i].Flags = 0x200;
            }
            else if (levelDifference < 0) {
                TrackList[i].Flags = 0x80;
            }
            else if (levelDifference == 0) {
                TrackList[i].Flags = 0x40;
            }
            else {
                TrackList[i].Flags = ((levelDifference >= 3) - 1 & 0x10) + 0x10;
            }

            if (g_pCharInfo != 0 && g_pCharInfo->Class == CLASS_RANGER
                && TrackList[i].Entity->Type == 1) {
                if ((g_TrackFilter & 1) && (TrackList[i].Flags & 0x100))
                    flag = 1;
                else if ((g_TrackFilter & 2) && (TrackList[i].Flags & 0x80))
                    flag = 1;
                else if ((g_TrackFilter & 4) && (TrackList[i].Flags & 0x40))
                    flag = 1;
                else if ((g_TrackFilter & 8) && (TrackList[i].Flags & 0x20))
                    flag = 1;
                else if ((g_TrackFilter & 0x10) && (TrackList[i].Flags & 0x10))
                    flag = 1;
                else if ((g_TrackFilter & 0x20) && (TrackList[i].Flags & 0x200))
                    flag = 1;
            }

            if (TrackList[i].Entity->Type == 0) {
                TrackList[i].Flags |= 2;
                int mode = g_TrackPlayers;
                if (mode == 0) goto flag_one;
                if (mode == 1) { flag = 0; goto flag_done; }
                if (mode != 2) goto flag_done;
                if (g_GroupLeader[0] == 0) goto flag_one;
                {
                    for (int member = 0; member < 5; member++) {
                        if (g_GroupNames[member][0] != 0 && g_GroupMembers[member] != 0 && TrackList[i].Entity == g_GroupMembers[member])
                            goto flag_done;
                    }
                }
flag_one:
                flag = 1;
            }
flag_done:

            unsigned short petOwnerId = TrackList[i].Entity->PetOwnerSpawnId;
            if (petOwnerId != 0) {
                EQPlayer* iv;
                if (petOwnerId <= 0 || petOwnerId >= 5000)
                    iv = 0;
                else
                    iv = g_EntityArray[petOwnerId];
                if (iv != 0 && iv->Type != 1)
                    TrackList[i].Flags |= 4;
            }

            if (flag == 1)
                TrackList[i].Flags |= 1;
        }
        i++;
        remaining += -1;
    } while (remaining != 0);
}
