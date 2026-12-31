#include "CDisplay.h"
#include "CTrackingWnd.h"
#include "CPetInfoWnd.h"
#include "CInspectWnd.h"
#include "EQ_Item.h"
#include "EQ_Equipment.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
// 0x0050723d EQPlayer_~EQPlayer
// EXPERIMENT: real C++ delete expression for the Actor tail (je-past-store)

#include "EQPlayer.h"
class EQ_PC;
struct CPetInfoWnd;
struct CTrackingWnd;
struct CInspectWnd;

#include "EQPMInfo.h"






// free / IAT callees
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);     // 0x005e3138 EnterCriticalSection IAT
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);     // 0x005e313c LeaveCriticalSection IAT

// globals
class EQ_Equipment;
extern "C" unsigned char g_0x008092d8;   // is_new_ui
#include "EQ_Main.h"
extern "C" char            g_0x00795400;   // critical section object

#include "EQMisc.h"   // g_bNewUI
EQPlayer::~EQPlayer()   // 0x0050723d
{
    void* cs = &g_0x00795400;

    g_pDisplay->SetNameSpriteState(this, 0); // 0x004b0bd9
    EnterCriticalSection(cs); // 0x005e3138

    if (Prev != 0 && Next != 0) {
        Prev->Next = Next;
        Next->Prev = Prev;
    } else if (Prev == 0 && Next != 0) {
        Next->Prev = 0;
        g_pEntityList = Next;
    } else if (Next == 0 && Prev != 0) {
        Prev->Next = 0;
    } else {
        Next = 0;
        Prev = 0;
        g_pEntityList = 0;
        if (g_pUnarmedWeapon != 0) {
            ::operator delete(g_pUnarmedWeapon);  // 0x005c63b3
            g_pUnarmedWeapon = 0;
        }
    }
LAB_c1:

    {
        unsigned short race = Race;
        if (race == RACE_SHIP || race == RACE_LAUNCH || race == RACE_BOAT || race == RACE_GHOST_SHIP ||
            (ActorInfo != 0 && (ActorInfo->Rider != 0 || ActorInfo->Mount != 0))) {
            CleanUpVehicle(); // 0x00508152
        }
    }

    {
        EQPlayer* currentEntity = g_pEntityList;
        for (; currentEntity != 0; currentEntity = currentEntity->Next) {
            if (currentEntity != this && currentEntity->ActorInfo != 0) {
                EQPlayer** riderPtr = &currentEntity->ActorInfo->Rider;
                if (*riderPtr == this) {
                    *riderPtr = 0;
                }
            }
        }
    }

    if (g_pSelf != 0) {
        EQPMInfo* selfActor = (EQPMInfo*)g_pSelf->ActorInfo;
        if (selfActor != 0 && (int)SpawnId == (int)selfActor->PetID) {
            selfActor->PetID = -1;
            if (g_bNewUI != 0 && g_pPetInfoWnd != 0) {
                g_pPetInfoWnd->Update(); // 0x0042cd31
            }
        }
    }

    DeleteMyMissiles();   // 0x0050bddc
    CleanUpMyEffects();   // 0x005081a8

    if (CharInfo != 0) {
        CharInfo->SpawnInfo = 0;
    }
    if (g_pTarget == this) {
        g_pTarget = 0;
    }
    if (g_pTrackingHiddenTarget == this) {
        g_SkillInUse = -1;   // 0x007989e2
        g_pTrackingHiddenTarget = 0;
    }
    if (this == g_pControlledPlayer) {
        if (this == g_pSelf) {
            g_pControlledPlayer = 0;
            g_pSelf = 0;
        } else {
            if (g_pCharInfo != 0) {
                _GAMEBUFFINFO* spellEffect = g_pCharInfo->GetPCSpellAffect(0x43, 0); // 0x004c69fe
                g_pCharInfo->RemovePCAffect((int)(spellEffect)); // 0x004cb0d4
            }
            g_pControlledPlayer = g_pSelf;
        }
    }

    if (Type == 0) {
        int* actorInfo = (int*)g_GroupMembers;
        do {
            if (*actorInfo == (int)this) {
                *actorInfo = 0;
            }
            actorInfo++;
        } while ((int)actorInfo < (int)(g_GroupMembers + 5));
    }

    if (g_bNewUI != 0) {
        if (g_pTrackingWnd != 0) {
            g_pTrackingWnd->RemovePlayerFromTracking(this); // 0x00438f7c
        }
        if (g_pInspectWnd != 0) {
            g_pInspectWnd->PlayerBeingDeleted(this); // 0x00421238
        }
    } else {
        int index = 0;
        TrackEntry* trackEntry = g_pEQMain->TrackList;
        while (index < 1000) {
            if (g_pEQMain != 0 && trackEntry->Entity == this) {
                g_pEQMain->TrackList[index].Entity = 0;
                g_pEQMain->TrackList[index].Distance = -1.0f;
                g_pEQMain->TrackList[index].Index = -1;
                g_pEQMain->TrackList[index].Flags = 0;
                break;
            }
            index = index + 1;
            trackEntry = trackEntry + 1;
        }
    }

    ClearFollowers();   // 0x00507acd
    if (ActorInfo != 0) {
        delete ActorInfo;   // 0x00520efb
        ActorInfo = 0;
    }

    g_pDisplay->NearbyActorsTime = 0;
    LeaveCriticalSection(cs); // 0x005e313c

    unsigned short sid = SpawnId;
    if (sid > 0 && sid < 5000) {
        g_EntityArray[sid] = 0;
    }
}
