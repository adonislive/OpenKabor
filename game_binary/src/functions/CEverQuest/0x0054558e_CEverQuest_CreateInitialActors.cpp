#include "EQPlayer.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcmp (the real C runtime header)
#include "EQItemList.h"   // g_pEQItemList
extern int g_0x007f949c; // best guess: EQ_POINTER_GROUND_SPAWN_INFO, pinstEQItemList
#include "EQMissile.h"
// 0x0054558e CEverQuest_CreateInitialActors
#include "EQMoneyList.h"

#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQPMInfo.h"
void CEverQuest::CreateInitialActors()   // 0x0054558e
{
    char actorDefName[0x80];
    EQPlayer* entity = g_pEntityList;
    while (entity) {
        if ((int)(entity)->ActorInfo->ActorInstance == 0) {
            g_pDisplay->CreatePlayerActor(entity); // 0x004adf2c
            g_pDisplay->ChangeLight(entity); // 0x004af2a3
            if (g_pCharInfo != 0) {
                if (strcmp(g_pCharInfo->Name, entity->Name) == 0) {  // 0x005c6940
                    g_pSelf = entity;
                    entity->StandingState = 100;
                    g_pCharInfo->StandingState = 100;
                    g_pControlledMissile = 0;
                    g_pControlledPlayer = g_pSelf;
                    g_pDisplay->SetViewActor((int)(entity)->ActorInfo->ActorInstance); // 0x004ac9f7
                }
            }
            if ((char)(entity)->Type == 1)
                entity->MakeRiderMountUp(); // 0x0051fcf5
        }
        entity = entity->Next;
    }
    int item = g_pEQItemList;   // 0x007f949c
    while (item) {
        if (*(int*)(item + 0x14) == 0) {
            sprintf(actorDefName, "%s_ACTORDEF", (char*)(item + 0x9c));  // 0x005c5f6c; 0x00609364
            *(int*)(item + 0x14) = ((g_pDisplay)->*(int (CDisplay::*)(char*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)(actorDefName, *(float*)(item + 0x98), *(float*)(item + 0x94), *(float*)(item + 0x90), *(float*)(item + 0x8c), 0.0f, 0.0f, 1, 1);   // 0x004b0120 (definer takes int coordinates)
        }
        item = *(int*)(item + 0x4);
    }
    int money = (int)EQMoneyList::top;  // top 0x007f94a0
    while (money) {
        if (*(int*)(money + 0x34) == 0) {
            *(int*)(money + 0x34) = ((g_pDisplay)->*(int (CDisplay::*)(char*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)((char*)(money + 0x50), *(float*)(money + 0x38), *(float*)(money + 0x3c), *(float*)(money + 0x40), *(float*)(money + 0x44), *(float*)(money + 0x48), 0.0f, 1, 1);   // 0x004b0120 (definer takes int coordinates)
        }
        money = *(int*)(money + 0x4);
    }
}
