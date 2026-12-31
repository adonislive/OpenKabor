#include "CTrackingWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x00438d53 CTrackingWnd_DoTrackFilter
extern "C" char g_0x0079140c[64];   // GroupLeader (byte)

__inline int GetEQPFromID(unsigned short id)
{
    if (id <= 0 || id >= 5000)
        return 0;
    return (int)g_EntityArray[id];
}



#include "EQMisc.h"   // g_GroupLeader
void CTrackingWnd::DoTrackFilter(bool updateList)   // 0x00438d53
{
    for (int i = 0; i < 1000; i++) {
        if (Entries[i].Entity) {
            int myLevel = 1;
            int filtered = 0;
            Entries[i].Flags = 0;
            if (g_pCharInfo)
                myLevel = g_pCharInfo->Level;
            int level = Entries[i].Entity->Level;
            int value = level - myLevel;
            int levelThreshold;
            switch (myLevel) {
            case 0x3d:
                levelThreshold = 0x30;
                break;
            case 0x3e:
                levelThreshold = 0x33;
                break;
            default:
                if (myLevel <= 0x3c)
                    levelThreshold = myLevel * 3 / 4;
                else
                    levelThreshold = myLevel - 10;
                break;
            }
            if (levelThreshold > level && value < -3) {
                Entries[i].Flags = 0x100;
                level = Entries[i].Entity->Level;
                value = level - levelThreshold;
                int levelSquared100 = level * level * 100;
                if (myLevel < 0x37) value--;
                if (myLevel < 0x29) value--;
                if (myLevel < 0x1f) value--;
                if (value == -4 || value == -5)
                    value = levelSquared100 * -80 / 100;
                else
                    value = levelSquared100 / 5 * value;
                if (levelSquared100 + value > 0 && myLevel >= 8)
                    Entries[i].Flags = 0x200;
            } else if (value < 0) {
                Entries[i].Flags = 0x80;
            } else if (value == 0) {
                Entries[i].Flags = 0x40;
            } else {
                Entries[i].Flags = ((value >= 3) - 1 & 0x10) + 0x10;
            }

            if ((int)g_pCharInfo
                && (char)g_pCharInfo->Class == CLASS_RANGER
                && (char)Entries[i].Entity->Type == 1
                && ( ((g_TrackFilter & 1) && (Entries[i].Flags & 0x100))
                  || ((g_TrackFilter & 2) && (Entries[i].Flags & 0x80))
                  || ((g_TrackFilter & 4) && (Entries[i].Flags & 0x40))
                  || ((g_TrackFilter & 8) && (Entries[i].Flags & 0x20))
                  || ((g_TrackFilter & 0x10) && (Entries[i].Flags & 0x10))
                  || ((g_TrackFilter & 0x20) && (Entries[i].Flags & 0x200)) ))
                filtered = 1;

            if ((char)Entries[i].Entity->Type == 0) {
                Entries[i].Flags |= 2;
                if (g_TrackPlayers == 0) {
                    filtered = 1;
                } else if (g_TrackPlayers == 1) {
                    filtered = 0;
                } else if (g_TrackPlayers == 2) {
                    if (g_GroupLeader[0]) {
                        int* idp = (int*)g_GroupMembers;
                        char* namep = g_GroupNames[0];   // 0x007912b5
                        do {
                            if (*namep && *idp && Entries[i].Entity == (EQPlayer*)*idp)
                                goto SKIP;
                            namep += 0x40;
                            idp++;
                        } while ((int)namep < (int)(g_GroupNames[0] + 0x140));   // 0x007912b5
                    }
                    filtered = 1;
                }
            }
SKIP:
            {
                unsigned short petOwnerId = Entries[i].Entity->PetOwnerSpawnId;
                if (petOwnerId) {
                    value = GetEQPFromID(petOwnerId);
                    if (value && (char)((EQPlayer*)value)->Type != 1)
                        Entries[i].Flags |= 4;
                    if (filtered == 1)
                        Entries[i].Flags |= 1;
                } else {
                    if (filtered == 1)
                        Entries[i].Flags |= 1;
                }
            }
        }
    }
    if (updateList)
        UpdateTrackingList(0); // 0x00438722
}
