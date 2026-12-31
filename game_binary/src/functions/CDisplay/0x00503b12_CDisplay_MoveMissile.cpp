#include "SpellManager.h"
class EQPlayer;
#include "EQMissile.h"
// 0x00503b12 CDisplay::MoveMissile

namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CDisplay.h"
#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
extern "C" bool  IsValidSpellIndex(int);                                // 0x004d79ea; IsValidSpellIndex
int __cdecl CastRay(EQPlayer* sourceEntity, float targetY, float targetX, float targetZ);   // definer's C++ declaration; 0x004f20db


// The collision callbacks passed below, by symbol (were raw numbers: no relocation)
int __cdecl ActorFilter(int);                       // 0x004b37d9 (CDisplay/)
int __cdecl DefaultCollsnCallback(int*);                      // 0x004b37c7 (CDisplay/)
extern "C" int __cdecl CollsnCallbackForMissile(unsigned long*, unsigned long*, float);   // 0x00503a5f (CDisplay/)

#include "EQGfx_Dx8.h"   // t3dGetActorLocation, s3dCollideActorWithWorld, s3dCollideActorWithWorldAlongUnitDirection
extern "C" __declspec(dllimport) void __stdcall SetWindowTextA(int, char*); // 0x005e3294 SetWindowTextA

struct Loc { float Y; float X; float Z; float pitch; float roll; float flags; int tail; };

#include "EQ_Spell.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
extern "C" char string_XYZHVPFHVXYZLVZ00[];   // 0x0060e3f4
extern "C" float g_0x0079896c;   // 0x0079896c
extern "C" float g_0x00798970;   // 0x00798970
extern "C" float g_0x00798974;   // 0x00798974
extern "C" int g_0x0063be90;   // 0x0063be90
// 0x00503b12
// On purpose, the char* parameter: typing it EQMissile* puts the name EQMissile into CDisplay.h, and every form of that
// (a forward declaration, or struct EQMissile* in the declaration) moved EBX / EBP in EQ_CharCreateS's ctor
// (0x00440530, 10 bytes; 0 of 4 twice). The body reads the missile through m alone.
int CDisplay::MoveMissile(char* missile)
{
    EQMissile* m = (EQMissile*)missile;
    char* slot;
    char shouldUpdate = 1;
    PhysicsBlock* pos;   // On purpose, the view (PhysicsBlock, EQMissile.h): m's 12-float block, kept in its own register as the
                         // original holds it (lea esi,[ebx+0xc]). Read as m->Y and so on instead, the function's size changed
                         // (0 of 4, measured, all 57 pos-> reads rewritten).
    float heightDifference;
    int actorId;
    struct { float collisionDistance; float oldPos[3]; } ob;
    struct { float zDifference; float terrain[7]; } tg;
    float missilePos[3];
    Loc loc;
    float buf70[3];
    float buf7c[3];
    char debugText[256];
    float xDifference;
    int moved;
    int zPos;   // int move on purpose (measured): Z goes through zPos as an int; as a float (zPos = ob.oldPos[2],
                // tg.terrain[2]; pos->Z = zPos) MoveMissile's code changes (0 of 4)
    EQPMInfo* md;

    unsigned int currentTime = ((unsigned int)EqGetTime());
    this->GameTimeMs = currentTime;
    if (m == 0) return 1;
    slot = (char*)m->ActorInfo;
    pos = (PhysicsBlock*)&m->Y;
    actorId = (int)((EQPMInfo*)slot)->ActorInstance;
    ((UdpLibrary::UdpManager*)m)->ProcessIcmpErrors();   /* 0x0043777e */
    if (actorId == 0) return 1;

    t3dGetActorLocation(actorId, tg.terrain);   // 0x007f99c8

    missilePos[0] = pos->Y; missilePos[1] = pos->X; missilePos[2] = pos->Z;
    ob.oldPos[0] = pos->Y; ob.oldPos[1] = pos->X; ob.oldPos[2] = pos->Z;

    float vy = pos->MovementSpeedY;
    if (vy >= 0.001f || pos->MovementSpeedY <= -0.001f || pos->MovementSpeedX >= 0.001f || pos->MovementSpeedX <= -0.001f ||
        pos->MovementSpeedZ >= 0.001f || pos->MovementSpeedZ <= -0.001f) {
        float fh = GetFloorHeight(tg.terrain[0], tg.terrain[1], tg.terrain[2] + 1.0f); // 0x004b395c
        if (fh != -1e27f) ((EQPMInfo*)slot)->FloorZ = fh;
    }

    if (g_0x0063be90 != 0) {   // 0x0063be90
      EQMissile* dbgTarget = g_pControlledMissile;
      if (dbgTarget != 0 && dbgTarget == m) {
        sprintf(debugText, string_XYZHVPFHVXYZLVZ00,  // 0x005c5f6c; 0x0060e3f4
                     tg.terrain[0], tg.terrain[1], tg.terrain[2], tg.terrain[3],
                     pos->Pitch, ((EQPMInfo*)slot)->FloorZ,
                     pos->MovementSpeedY, pos->MovementSpeedX, pos->MovementSpeedZ);
        SetWindowTextA(g_HWnd, debugText); // 0x005e3294
      }
    }

    xDifference = missilePos[0] - tg.terrain[0];
    heightDifference = missilePos[1] - tg.terrain[1];
    tg.zDifference = missilePos[2] - tg.terrain[2];
    if (xDifference < 0.001f && xDifference > -0.001f &&
        heightDifference < 0.001f && heightDifference > -0.001f &&
        tg.zDifference < 0.001f && tg.zDifference > -0.001f) {
        shouldUpdate = 0;
        if (((EQPMInfo*)slot)->BodyEnvironment >= 5 &&
            ((EQPMInfo*)slot)->SwimStartTime == 0) {
            ((EQPMInfo*)slot)->SwimStartTime = this->GameTimeMs;
        }
    }

    if (pos->MovementSpeedY < 0.001f && pos->MovementSpeedY > -0.001f && pos->MovementSpeedX < 0.001f && pos->MovementSpeedX > -0.001f &&
        pos->MovementSpeedZ < 0.001f && pos->MovementSpeedZ > -0.001f) {
        if (m->ItemSkill == 9) {
            if (!IsValidSpellIndex(m->DamageOrSpellId)) goto do_delete;   // 0x004d79ea
            int sid = m->DamageOrSpellId;
            EQ_Spell* spell;
            if (sid < 0 || sid >= 0xfa0)
                spell = g_pSpellManager->DefaultSpell;
            else
                spell = g_pSpellManager->Spells[sid];
            if (spell == 0) goto do_delete;
            if (spell->SpellAffectIndex(0x4c) != 0) { // 0x004d79c8
                m->ActorInfo->Unknown300 = 1;
                md = m->ActorInfo;
                unsigned int ct = this->GameTimeMs;
                if (ct > md->PrimaryAttackTimer) {
                    char* h = *(char**)&g_pEntityList;   // 0x007f9498
                    slot = h;
                    md->PrimaryAttackTimer = ct + 2000;
                    if (h != 0) {
                        do {
                            if (((EQPlayer*)slot)->MovementSpeed != 0.0f) {
                                float dist = g_pDisplay->TrueDistance( // 0x004b1ed3
                                    pos->Y, pos->X, pos->Z,
                                    ((EQPlayer*)slot)->Y, ((EQPlayer*)slot)->X,
                                    ((EQPlayer*)slot)->Z, 1.0f);
                                if (dist <= spell->AERange * 2.5f &&
                                    CastRay((EQPlayer*)slot, pos->Y, pos->X, pos->Z) != 0) {   // 0x004f20db
                                    m->HitActor((T3D_tagACTORINSTANCE*)((EQPlayer*)slot)->ActorInfo->ActorInstance, 1);
                                }
                            }
                            slot = (char*)((EQPlayer*)slot)->Next;
                        } while (slot != 0);
                    }
                }
            } else {
                unsigned short widx = m->ShooterId;
                if (widx > 0 && widx < 0x1388)
                    slot = *(char**)((char*)g_EntityArray + (unsigned int)widx * 4);   // 0x0078c47c
                else slot = 0;
                if (g_pDisplay->TrueDistance( // 0x004b1ed3
                        pos->Y, pos->X, pos->Z,
                        g_pSelf->Y,
                        g_pSelf->X,
                        g_pSelf->Z, 1.0f)
                        <= spell->AERange &&
                    slot != 0 &&
                    CastRay((EQPlayer*)slot,   // 0x004f20db
                        g_pSelf->Y,
                        g_pSelf->X,
                        g_pSelf->Z) != 0) {
                    if (this->GameTimeMs > m->ActorInfo->PrimaryAttackTimer) {
                        m->ActorInfo->PrimaryAttackTimer = this->GameTimeMs + 3000;
                        m->HitActor(
                            (T3D_tagACTORINSTANCE*)g_pSelf->ActorInfo->ActorInstance, 1);
                    }
                }
            }
        }
        if (this->GameTimeMs <= m->ActorInfo->DeathTimer)
            goto do_update;
        goto do_delete;
    }

    if (this->GameTimeMs > m->ActorInfo->DeathTimer)
        goto do_delete;

    if (shouldUpdate != 0) {
        moved = s3dCollideActorWithWorld(actorId, this->World, this->RenderContext,   // 0x007f97f0
                     missilePos, (int)ActorFilter, (int)CollsnCallbackForMissile, m,   /* 0x004b37d9, 0x00503a5f */ ob.oldPos, buf70, &ob.collisionDistance, 0);   // 0x004b37d9; 0x00503a5f
    } else {
        ob.collisionDistance = 0.0f;
        moved = 0;
    }

    if (moved != 0) goto set_terrain;

    if ((char)m->ActorInfo->MissileFinished == 1) {
        pos->Y = ob.oldPos[0];
        m->X = ob.oldPos[1];   // X and Z from m, as the original addresses them
        m->Z = ob.oldPos[2];
        goto do_delete;
    }
    {
        char* outSlot;
        if (ob.collisionDistance > 0.0f &&
            s3dCollideActorWithWorldAlongUnitDirection(actorId, this->World, this->RenderContext,   // 0x007f97f4
                 buf70, ob.collisionDistance, (int)ActorFilter, (int)DefaultCollsnCallback, 0,   /* 0x004b37d9, 0x004b37c7 */ ob.oldPos, buf7c, &outSlot) != 0)   // 0x004b37c7; 0x004b37d9
            goto set_terrain;
    }

    pos->Y = ob.oldPos[0]; pos->X = ob.oldPos[1]; zPos = *(int*)&ob.oldPos[2];   // int move on purpose (measured; see zPos)
    goto merge_z;

set_terrain:
    pos->Y = tg.terrain[0]; pos->X = tg.terrain[1]; zPos = *(int*)&tg.terrain[2];   // int move on purpose (measured; see zPos)

merge_z:
    *(int*)&pos->Z = zPos;   // int move on purpose (measured; see zPos)

do_update:
    this->CameraY = pos->Y;
    this->CameraX = pos->X;
    this->CameraZ = pos->Z;
    if (_imp__t3dGetRegionFromWorldAndXYZ(this->World, &this->CameraY) == 0) {   // 0x007f9a2c
        pos->MovementSpeedY = 0.0f; pos->MovementSpeedX = 0.0f; pos->MovementSpeedZ = 0.0f;
        if (_imp__t3dGetRegionFromWorldAndXYZ(this->World, tg.terrain) == 0) {   // 0x007f9a2c
            pos->Y = g_0x0079896c;   // 0x0079896c
            pos->X = g_0x00798970;   // 0x00798970
            pos->Z = g_0x00798974;   // 0x00798974
        } else {
            pos->Y = tg.terrain[0]; pos->X = tg.terrain[1]; pos->Z = tg.terrain[2];
        }
    }
    if ((int)m->ActorInfo->LightInfo != 0)
        MoveLight((int)m->ActorInfo->LightInfo, &pos->Y); // 0x004b4a9e

    {
        loc.Z = pos->Z;
        loc.Y = pos->Y;
        loc.flags = 0.0f;
        loc.X = pos->X;
        loc.pitch = pos->Heading;
        loc.roll = pos->ViewActorPitch;
        if (tg.terrain[2] - loc.Z < 0.001f && tg.terrain[2] - loc.Z > -0.001f && pos->MovementSpeedZ < -1.0f)
            pos->MovementSpeedZ = -1.0f;
    }
    _imp__t3dSetActorLocation(this->World, actorId, &loc.Y);   // 0x007f9ac4
    return 1;

do_delete:
    m->~EQMissile();   // 0x00502dfa
    ::operator delete(m);  // 0x005c63b3
    return 0;
}
