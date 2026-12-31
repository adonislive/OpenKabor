#include "CTrackingWnd.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "EQ_PC.h"
class EQPlayer;
#include "EQPlayer.h"
// 0x0043885a CTrackingWnd_GenerateTrackingList
// __thiscall, this=ESI, void return

extern "C" char g_0x0079140c[64];   // GroupLeader (byte)

#include "CDisplay.h"




#include "EQPMInfo.h"
#include "EQMisc.h"   // g_GroupLeader
void CTrackingWnd::GenerateTrackingList()   // 0x0043885a
{
    float threshold;
    int count;

    if (g_ZoneInfo.TimeType == 2 || g_ZoneInfo.TimeType == 1 || g_ZoneInfo.TimeType == 5) {   // 0x0079892C
        short trackingSkill = g_pCharInfo->Skills[SKILL_TRACKING];
        threshold = (float)(int)trackingSkill * 10.0f + 500.0f;
        if (trackingSkill > 100)
            threshold += (float)((int)trackingSkill - 100) * 10.0f;
    } else {
        short trackingSkill = g_pCharInfo->Skills[SKILL_TRACKING];
        threshold = (float)((int)trackingSkill / 2) + 500.0f;
        if (trackingSkill > 100)
            threshold += (float)((int)trackingSkill - 100) * 4.0f;
    }

    for (int i = 0; i < 1000; i++)
        RemovePlayerFromTracking(i); // 0x00438fc5

    count = 0;
    if (g_GroupLeader[0]) {
        int* idPtr = (int*)g_GroupMembers;
        char* namePtr = g_GroupNames[0];   // 0x007912b5
        do {
            if (*namePtr && *idPtr) {
                Entries[count].Distance = g_pDisplay->PlayerDistance((EQPlayer*)(*idPtr), g_pSelf, 0.0f); // 0x004b1f80
                Entries[count].Entity = (EQPlayer*)*idPtr;
                Entries[count].Index = count;
                count++;
            }
            namePtr += 0x40;
            idPtr++;
        } while ((int)namePtr < (int)(g_GroupNames[0] + 0x140));   // 0x007912b5
    }

    EQPlayer* entityTested = g_pEntityList;
    if (entityTested != 0) {
        do {
            if (entityTested != g_pSelf
                && (unsigned char)(entityTested)->Type <= 1
                && entityTested->Race != 0x8f   // a race id without a client text (GetRaceDesc names none): stays a number
                && (int)(entityTested)->ActorInfo->Rider == 0
                && entityTested->Race != RACE_BOAT
                && entityTested->Race != RACE_SHIP
                && entityTested->Race != RACE_LAUNCH
                && entityTested->Race != RACE_GHOST_SHIP
                && entityTested->Race != 0x8e   // a race id without a client text (GetRaceDesc names none): stays a number
                && g_pDisplay->IsInvisible(g_pSelf, entityTested) == 0) // 0x004afa90
            {
                char isInGroup = 0;
                if (g_GroupLeader[0]) {
                    int* idPtr = (int*)g_GroupMembers;
                    char* namePtr = g_GroupNames[0];   // 0x007912b5
                    do {
                        if (*namePtr && *idPtr == (int)entityTested)
                            isInGroup = 1;
                        namePtr += 0x40;
                        idPtr++;
                    } while ((int)namePtr < (int)(g_GroupNames[0] + 0x140));   // 0x007912b5
                }
                if (count < 1000 && !isInGroup) {
                    float dist = g_pDisplay->PlayerDistance(entityTested, g_pSelf, 0.0f); // 0x004b1f80
                    Entries[count].Distance = dist;
                    if (dist <= threshold) {
                        Entries[count].Entity = entityTested;
                        Entries[count].Index = count;
                        count++;
                    }
                }
            }
            entityTested = entityTested->Next;
        } while (entityTested != 0);
    }

    DoTrackSort(0); // 0x00438a9b
    DoTrackFilter(0); // 0x00438d53
    UpdateTrackingList(0); // 0x00438722
}

