#include "CDisplay.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // _stricmp, memset, strcat, strcpy (the real C runtime header)
#include "EQ_Character.h"
#include "EqMobileEmitter.h"
#include "CPetInfoWnd.h"
#include "AltAdvManager.h"
// 0x00506802 EQPlayer::EQPlayer(EQPlayer*, unsigned char, unsigned short, unsigned char, char*)
// Monster copy-constructor. this=ESI, /Os, __EH_prolog SEH frame (from new-expressions), RET 0x14.

#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" {
    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy

}
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);            // 0x005e3138 EnterCriticalSection
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);            // 0x005e313c LeaveCriticalSection
extern int g_0x007b9648; // best guess: EQ_ZONE_ID
extern int g_0x007cd6d0; // best guess: meditationExpirationTime

class EQ_Equipment;
extern "C" char  g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" unsigned char g_0x008092d8;   // is_new_ui
extern "C" char  g_0x007cd800;
extern "C" int   g_0x00798ac8;   // savedPlayerPitch
extern "C" int   g_0x00795400;   // critical section

struct EQPTemp { char raw[0x20]; };

#include "EQ_Equipment.h"

#include "EQPMInfo.h"







#define P     ((EQPlayer*)p)   // this, through the local p (the bytes need p as the base)
#define Q     ((EQPlayer*)q)   // src, through the local q
#define PI(m) (*(int*)&P->m)   // a 4-byte field moved as a raw int (int moves, not FPU loads)
#define QI(m) (*(int*)&Q->m)
#define PC(m) (*(char*)&P->m)   // a byte field written as a signed char: on purpose (measured), the |= 0xff stores below change the code as P->m

EQPlayer::EQPlayer(EQPlayer* src, unsigned char gender, unsigned short raceId, unsigned char classId, char* name)   // 0x00506802
{
    char* q = (char*)src;
    char* p = (char*)this;
    char* pw = (char*)this + ((char*)&gender - (char*)&gender);   // an alias of this on purpose (measured): writing GuildId / LevitationState / BodyType through P instead changes the code
    unsigned char gc;
    unsigned short rc;

    ((char)memset(this, 0, 0x160));  // 0x005c6810

    if (g_pEntityList == 0)
        InitializeIDArray(); // 0x00520a70

    if (name)
        strcpy(P->Name, name);  // 0x005c63c0

    if (src)
        strcpy(P->Name, Q->Name);  // 0x005c63c0

    PI(CharInfo) = 0;
    P->PetOwnerSpawnId = 0;
    P->IsGameMaster = 0;
    PI(Unknown120) = 0;
    P->Deity = 0;
    P->AnimVariation = 0;
    P->HairColor = 0xff; P->BeardColor = 0xff; P->EyeColor1 = 0xff; P->EyeColor2 = 0xff; P->HairStyle = 0xff; P->BeardStyle = 0xff;
    EnterCriticalSection(&g_0x00795400); // 0x005e3138

    if (g_pEntityList == 0) {
        g_pEntityList = (EQPlayer*)(int)this;
        PI(Next) = 0;
        PI(Prev) = 0;
    } else {
        g_pEntityList->Prev = this;
        PI(Next) = (int)g_pEntityList;
        PI(Prev) = 0;
        g_pEntityList = (EQPlayer*)(int)this;
    }

    P->Height = -1.0f;
    if (g_pCharInfo && _stricmp(P->Name, g_pCharInfo->Name) == 0) {  // 0x005ca3d0
        EQ_PC* ci = g_pCharInfo;
        PI(CharInfo) = (int)ci;
        if (ci)
            ci->SpawnInfo = this;
        else
            EQTRACE((int)"LocalPC is NULL in EQPlayer constr. for %s\n",(int)(P->Name));   // 0x00402314; 0x0060fd84
    }

    if (g_pUnarmedWeapon == 0)
        g_pUnarmedWeapon = new EQ_Equipment();   // EQ_Equipment ctor 0x004cd7e8

    PC(Texture) |= 0xff;
    PC(HeadTexture) |= 0xff;
    PI(CameraHeightOffset) = 0x40b00000;     // 5.5f
    PI(Unknown0F4) = 0x40400000;     // 3.0f
    P->FitHeight = 0.0f;
    PI(WalkSpeed) = 0x3eeb851f;    // 0.46f
    PI(RunSpeed) = 0x3f333333;    // 0.7f

    if (src == 0) {
        // ---- fresh branch (fall-through, src==0) ----
        if (passed_solo == 0 && passed_tutorial == 0) {
            P->SpawnId = 0;
        } else {
            P->SpawnId = GetUnusedID(); // 0x005209c7
            if (raceId == 0xd8) {
                PI(WalkSpeed) = 0x3f333333;   // 0.7f
                PI(RunSpeed) = 0x3fb33333;   // 1.4f
            }
        }
        ((EQPlayer*)pw)->GuildId = -1;
        ((EQPlayer*)pw)->LevitationState = 0;
        ((EQPlayer*)pw)->BodyType = BODYTYPE_HUMANOID;
        gc = gender;
        P->Y = 0.0f;
        P->Gender = gc;
        rc = raceId;
        P->X = 0.0f;
        PI(Z) = 0x41100000;            // 9.0f
        P->IsLinkDead = 0;
        P->Heading = 0.0f;
        P->Race = rc;
        gc = classId;
        P->ViewActorPitch = 0.0f;
        P->Class = gc;
        P->MovementSpeed = 0.0f;
        P->VisibilityState = 0;
        P->MovementSpeedY = 0.0f;
        P->HpMax = 0x32;
        P->MovementSpeedX = 0.0f;
        P->HpCurrent = 0x32;
        P->IsSneaking = 0;
        P->MovementSpeedZ = 0.0f;
        P->StandingState = 0x64;
        P->LightType = 0;
        P->MovementSpeedHeading = 0.0f;
        P->IsPlayerKill = 0;
        P->Face = 0;
        P->MovementSpeedPitch = 0.0f;
        P->Pitch = 0.0f;
        {
            int i;
            for (i = 0; i < 9; i++) {
                P->EquipmentMaterialType[i] = 0;
                PI(EquipmentMaterialColor[i]) = 0;
            }
        }
        PI(AlternateAdvancementRank) |= 0xffffffff;
        P->IsAwayFromKeyboard = 0;
        P->Type = 0;
        PI(AnonymousState) = 0;
    } else {
        // ---- copy branch (LAB_00506ace) ----
        P->AnimVariation = Q->AnimVariation; P->HairColor = Q->HairColor; P->BeardColor = Q->BeardColor; P->EyeColor1 = Q->EyeColor1;
        P->EyeColor2 = Q->EyeColor2; P->HairStyle = Q->HairStyle; P->BeardStyle = Q->BeardStyle;
        PI(AlternateAdvancementRank) = QI(AlternateAdvancementRank);
        P->Deity = Q->Deity;
        P->IsGameMaster = Q->IsGameMaster;
        P->LevitationState = Q->LevitationState;
        PI(BodyType) = QI(BodyType);
        P->SpawnId = Q->SpawnId;
        P->IsLinkDead = Q->IsLinkDead;
        P->PetOwnerSpawnId = Q->PetOwnerSpawnId;
        PI(Y) = QI(Y); PI(X) = QI(X); PI(Z) = QI(Z); PI(Heading) = QI(Heading);
        PI(ViewActorPitch) = QI(ViewActorPitch); PI(MovementSpeed) = QI(MovementSpeed); PI(MovementSpeedY) = QI(MovementSpeedY); PI(MovementSpeedX) = QI(MovementSpeedX);
        PI(MovementSpeedZ) = QI(MovementSpeedZ); PI(MovementSpeedHeading) = QI(MovementSpeedHeading); PI(MovementSpeedPitch) = QI(MovementSpeedPitch); PI(Pitch) = QI(Pitch);
        P->Type = Q->Type; P->Class = Q->Class;
        P->Race = Q->Race;
        P->Gender = Q->Gender; P->Level = Q->Level;
        PI(WalkSpeed) = QI(WalkSpeed); PI(RunSpeed) = QI(RunSpeed);
        strcpy(P->Name, Q->Name);  // 0x005c63c0
        strcpy(P->LastName, Q->LastName);  // 0x005c63c0
        PI(ZoneId) = QI(ZoneId);
        P->HpMax = Q->HpMax; P->HpCurrent = Q->HpCurrent;
        P->VisibilityState = Q->VisibilityState; P->IsSneaking = Q->IsSneaking; P->IsPlayerKill = Q->IsPlayerKill; P->StandingState = Q->StandingState; P->LightType = Q->LightType;
        P->GuildId = Q->GuildId;
        P->GuildStatus = Q->GuildStatus;
        P->Face = Q->Face;
        P->Texture = Q->Texture;
        P->HeadTexture = Q->HeadTexture;
        PI(Height) = QI(Height); PI(Unknown0F4) = QI(Unknown0F4); PI(FitHeight) = QI(FitHeight);

        if ((signed char)P->Texture > -1 && LegalPlayerRace(-1)) { // 0x0050bd9d
            short i;
            for (i = 0; i < 9; i++) {
                short val;
                if (i != 0 && i < 7)
                    val = (signed char)P->Texture;
                else
                    val = Q->EquipmentMaterialType[i];
                P->EquipmentMaterialType[i] = val;
                PI(EquipmentMaterialColor[i]) = QI(EquipmentMaterialColor[i]);
            }
            PC(Texture) |= 0xff;
        } else {
            int i;
            for (i = 0; i < 9; i++) {
                P->EquipmentMaterialType[i] = Q->EquipmentMaterialType[i];
                PI(EquipmentMaterialColor[i]) = QI(EquipmentMaterialColor[i]);
            }
        }
        P->IsAwayFromKeyboard = Q->IsAwayFromKeyboard;
        PI(AnonymousState) = QI(AnonymousState);
    }

    // ---- common tail (LAB_00506dc2) ----
    PI(Unknown0A4) = 0;
    P->FitHeight = 0.0f;
    PI(Unknown110) = 0;
    P->Unknown118 = 0;
    P->Unknown15C = 0;
    if (src)
        P->Unknown15C = Q->Unknown15C;

    {
        EQPTemp temp;
        P->StructType = 3;
        GetActorTag((char*)(&temp)); // 0x0050845d
        strcat((char *)(&temp), (const char *)"_ACTORDEF");  // 0x005c63d0; 0x005fc574
        PI(ActorInfo) = (int)new EQPMInfo((char*)(&temp));
    }
    {
        EqMobileEmitter* o = P->ActorInfo->MobileEmitter;
        if (o)
            o->SetNpcHeight(P->Height); // 0x004d67d3
    }

    SetHeights(); // 0x0051f79b
    P->ActorInfo->DeathTimer = 0;
    g_pDisplay->CreatePlayerActor(this); // 0x004adf2c
    P->ActorInfo->FloorZ = g_pDisplay->GetFloorHeight(P->Y, P->X, P->Z); // 0x004b395c
    P->ActorInfo->ZCeiling = g_pDisplay->GetCeilingHeight(P->Y, P->X, P->Z, 0.5f); // 0x004b3b8a; 0x005e60ec
    if (P->ActorInfo->FloorZ == (-1.0e+27f)) {   // 0x005e76f4
        EQTRACE((int)"NO FLOOR when creating EQPlayer %s!\n", (int)(P->Name));   // 0x00402314; 0x005feb7c
        P->ActorInfo->FloorZ = 1.0f;
    }

    if (P->LevitationState != 0)
        P->ActorInfo->IsAffectedByGravity = 0;

    if (PI(CharInfo) != 0 && P->Type == 0) {
        (((EQ_Character*)PI(CharInfo))->*(void (EQ_Character::*)(char))&EQ_Character::DoLight)((char)P->LightType);   // 0x004b8ebc (re-typed: the caller's char argument kept)
        P->IsGameMaster = (unsigned char)((EQ_PC*)PI(CharInfo))->IsGameMaster;
    }

    if (PI(CharInfo) != 0 && P->Type == 0) {
        int charInfo = PI(CharInfo);
        if (charInfo != 0 && (((EQ_PC*)charInfo)->Expansions & 0x1c)) {
            int i = 0;
            int ptr = (int)((EQ_PC*)charInfo)->AlternateAdvancementAbility;
            int count = 0x78;
            int mask = 0xfff;
            do {
                unsigned short v = *(unsigned short*)ptr;
                unsigned short idx = (unsigned short)(v & mask);
                if (idx > 0 && idx < 0xe3) {
                    unsigned char rank = (unsigned char)((v >> 12) & 0xf);
                    P->ActorInfo->AltAdvAbilities[(v & mask)] = rank;
                } else if (idx != 0) {
                    fdebug((const char*)((int)"ERROR: EQPlayer(), PC Rec %d, ability \"%d\" is out of range.  Potential corruption.\n"),i, v & mask);   // 0x00564b10; 0x0060fd30
                }
                i++;
                ptr += 2;
                count--;
            } while (count);
        }
        PI(AlternateAdvancementRank) = g_pAltAdvManager->GetAbilityTitle(this); // 0x004b7db5
    }

    g_pDisplay->ChangeLight(this); // 0x004af2a3

    if (P->Unknown15C == 0 && P->Type == 1) {
        unsigned short rc = P->PetOwnerSpawnId;
        if (rc != 0) {
            int e;
            if (rc > 0 && rc < 0x1388)
                e = (int)g_EntityArray[rc];
            else
                e = 0;
            if (e != 0) {
                EQPMInfo* ent = ((EQPlayer*)e)->ActorInfo;
                if (ent != 0)
                    ent->PetID = P->SpawnId;
            }
        }
    }

    if (P->Race < 0x14b) {
        DisplayWeaponsAndArmor(); // 0x005079b0
        SetSounds(); // 0x0050c2c9
    }

    g_pDisplay->NearbyActorsTime = 0;
    LeaveCriticalSection(&g_0x00795400); // 0x005e313c

    if (P->Type == 1) {
        if (StartWorldDisplayZoneIndex == 0x47 && P->Race != RACE_HORSE) {   // 0x007b9648
            P->LevitationState = 1;
            P->ActorInfo->IsAffectedByGravity = 0;
        }
        MakeRiderMountUp(); // 0x0051fcf5
    }

    SetAndReserveID(P->SpawnId); // 0x00520a3f

    if (P->Unknown15C == 0) {
        EQPlayer* self = g_pSelf;
        if (self != 0) {
            unsigned short selfSpawnId = self->SpawnId;
            if (selfSpawnId != 0 && P->PetOwnerSpawnId == selfSpawnId) {
                int e = (int)(self)->ActorInfo;
                if (e != 0) {
                    ((EQPMInfo*)e)->PetID = P->SpawnId;
                    if (g_bNewUI != 0 && g_pPetInfoWnd != 0)
                        (g_pPetInfoWnd)->Update(); // 0x0042cd31
                }
            }
        }
    }

    if (PI(ActorInfo) != 0) {
        unsigned short race = P->Race;
        if (race == RACE_BOAT) {
            P->LevitationState = 2;
            P->ActorInfo->IsAffectedByGravity = 0;
            P->ActorInfo->LevitationMovementCounter = 1;
            P->ActorInfo->LevitationSize = 3;
            P->ActorInfo->LevitationMovementModifier = 0.005f;
        } else if (race == RACE_SHIP || race == RACE_LAUNCH || race == RACE_GHOST_SHIP) {
            P->ActorInfo->IsAffectedByGravity = 0;
        }
        if (PI(CharInfo) != 0) {
            int t = EqGetTime();
            int idx = 0;
            int cnt = 10;
            do {
                ActorInfo->RecastTimeout[idx] = ((EQ_PC*)CharInfo)->SpellGemCanUseOffset[idx] + t;
                idx++;
            } while (--cnt);
            int v = ((EQ_PC*)PI(CharInfo))->CanUseOffset + t;
            g_0x007cd6d0 = v;
            EQTRACE((int)"time is %d and can use is %d and offset is %d\n",t, v, ((EQ_PC*)PI(CharInfo))->CanUseOffset);   // 0x00402314; 0x0060fd00
            g_0x007cd800 = 0;
            P->ActorInfo->FizzleTimeout = (int)P->ActorInfo->RecastTimeout[8];
        }
    }

    P->Pitch = 0.0f;
    if (PI(CharInfo) != 0 && P->Type == 0) {
        PI(Pitch) = g_0x00798ac8;
        P->CharInfo->HandleSpecialPCAffects(1); // 0x004c62bd
    }

}
