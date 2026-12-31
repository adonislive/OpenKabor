#include <string.h>  // memcpy, strcpy (the real C runtime header)
#include "EQ_Guide.h"
#include "CPetitionQWnd.h"
// 0x004dce71 msg_pq_update -- the petition packet is one Petition record; index loops (c2 strength-reduces them to byte walkers)
#include "CEverQuest.h"
#include "EQMisc.h"   // g_bNewUI
extern "C" unsigned char g_0x008092d8;

int __cdecl msg_pq_update(Petition* petition)   // 0x004dce71
{
    Petition sorted[0x201];   // [0..0x1FF] the Petitions copied out for the sort; [0x200] the incoming petition when no entry has its Id
    int oldCount, bestId, outerIdx, bestPriority;
    if (petition->UserName[0] == 0) strcpy(petition->UserName, "Unknown User");  // 0x005c63c0; 0x00609380
    if (petition->last_checkin_time == 0) petition->last_checkin_time = petition->time_in;
    oldCount = g_pEverQuest->PetitionCount;
    if (g_pGuide != 0) g_pGuide->ListUpdating = 1;
    int found = 0;
    g_pEverQuest->num_active = petition->num_active;
    g_pEverQuest->PetitionCount = 0;
    sorted[0x200].Id = -1;
    int i1 = 0;
    do {
        if (g_pEverQuest->Petitions[i1].Id == petition->Id) {
            found = 1;
            memcpy(&g_pEverQuest->Petitions[i1], petition, 0xb8);  // 0x005c6c50
            int v = petition->Status;
            if (v == -1 || v == 1) g_pEverQuest->Petitions[i1].Id = -1;
        }
        i1++;
    } while (i1 < 0x200);
    int i2 = 0;
    do {
        memcpy(&sorted[i2], &g_pEverQuest->Petitions[i2], 0xb8);  // 0x005c6c50
        g_pEverQuest->Petitions[i2].Id = -1;
        g_pEverQuest->Petitions[i2].Priority = 0;
        g_pEverQuest->Petitions[i2].time_in = 0;
        i2++;
    } while (i2 < 0x200);
    if (!found) {
        memcpy(&sorted[0x200], petition, 0xb8);  // 0x005c6c50
        int v = petition->Status;
        if (v == -1 || v == 1) sorted[0x200].Id = -1;
    }
    outerIdx = 0;
    do {
        bestId = 0; int bestEntryIndex = -1; int idx = 0; unsigned int bestKey = 0xffffffff; bestPriority = -1;
        do {
            if (sorted[idx].Id >= 0) {
                int priority = sorted[idx].Priority;
                if (bestPriority < priority) {
                    bestEntryIndex = idx; bestKey = sorted[idx].last_checkin_time; bestPriority = priority; bestId = sorted[idx].Id;
                } else if (priority == bestPriority) {
                    if (sorted[idx].last_checkin_time < bestKey) {
                        bestEntryIndex = idx; bestPriority = priority; bestKey = sorted[idx].last_checkin_time; bestId = sorted[idx].Id;
                    } else if (sorted[idx].last_checkin_time == bestKey && sorted[idx].Id <= bestId) {
                        bestEntryIndex = idx; bestPriority = sorted[idx].Priority; bestKey = sorted[idx].last_checkin_time; bestId = sorted[idx].Id;
                    }
                }
            }
            idx++;
        } while (idx < 0x201);
        if (bestEntryIndex != -1) {
            memcpy(&g_pEverQuest->Petitions[outerIdx], &sorted[bestEntryIndex], 0xb8);  // 0x005c6c50
            sorted[bestEntryIndex].Id = -1;
        }
        if (g_pEverQuest->Petitions[outerIdx].Id > -1) g_pEverQuest->PetitionCount++;
        outerIdx++;
    } while (outerIdx < 0x200);
    if (g_pGuide != 0) g_pGuide->ListUpdating = 0;
    if (g_bNewUI != 0) { CPetitionQWnd* pw = g_pPetitionQWnd; if (pw != 0) (pw)->UpdatePetitions(); } // 0x0042d60b
    if (g_pGuide != 0 && g_pGuide->Page == 1 && oldCount != g_pEverQuest->PetitionCount) {
        g_pGuide->Deactivate(); g_pGuide->Activate(); g_pGuide->draw(); // 0x0044dd0b
    }
    return 1;
}
