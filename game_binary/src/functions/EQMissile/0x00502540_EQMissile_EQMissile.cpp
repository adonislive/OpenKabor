#include "EQ_Equipment.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Item.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
class EQ_PC;
class EQPlayer;
#include <string.h>  // strcpy (the real C runtime header)
extern const double g_0x005e8d20;   // 0x005e8d20 .rdata 0.7 (const: the binary holds it in .rdata; defined in EQMissile_data.cpp)
extern int g_0x007b9644; // best guess: CastingRelated_Particle__
#include "CDisplay.h"
// 0x00502540 EQMissile::EQMissile(EQ_Equipment*, EQPlayer*, EQMissile*, char*, unsigned char, unsigned short)
// __thiscall, this=ESI, /Os, __EH_prolog SEH frame, RET 24

#include "EQPlayer.h"
#include "EQ_Character.h"
typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);
extern "C" CRITICAL_SECTION g_0x0078bd00;

extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

// g_0x005e3c94: read by its address (data placement: the literal 0.001f sits at 0x005e3c94)

#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine

int __cdecl EQ_Character_CalculateDamageBonus(EQ_PC* CharInfo, int itemId, int* damagePtr);   // CalculateDamageBonus -- the definer's C++ declaration; 0x004c3cef
extern "C" bool  __cdecl IsValidSpellIndex(int);                         // 0x004d79ea; IsValidSpellIndex
extern "C" int   __cdecl send_message(int*, int, void*, int, char);  // 0x0054e51a; send_message
int __cdecl GetAnimNum(int skillId, int attackType, int isRangedAttack, float* animationSpeed);   // definer's C++ declaration; 0x004f29e9
#include "EQMisc.h"   // EqGetTime 0x004f35e0
#include "EQ_PC.h"
#include "Packets.h"   // Animation_Struct, message 0x40A1 out

#include "EQPMInfo.h"
#include "EQMissile.h"
// Left on purpose (measured): 7 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).

// On purpose: the clamp at the end reads MovementSpeedZ through this inline call, as the old local view's Vz() did.
// Read directly, the reload of +0x2C moves after fnstsw (0x00502c50, 7 bytes; 0 of 4).
static inline float Vz(EQMissile* m) { return m->MovementSpeedZ; }

// 0x00502540
EQMissile::EQMissile(EQ_Equipment* equip, EQPlayer* player, EQMissile* src,
                                   char* name, unsigned char weaponType, unsigned short targetId)
{
    EQ_PC* charPtr;
    EQ_Spell* spellPtr;   // [EBP-0x14]
    int dmg1;       // [EBP-0x10]
    EQ_Spell* spell;
    int dmg2;       // [EBP-0x18]
    EQPlayer* target;    // [EBP-0x1c]
    int flag20;     // [EBP-0x20]
    char shouldSend;

    dmg1 = (int)(&dmg1 - &dmg1);
    flag20 = 0;
    dmg2 = 0;
    target = 0;
    EnterCriticalSection(&g_0x0078bd00);

    EQMissile* head = g_pMissileList;
    if (head == 0) {
        g_pMissileList = this;
        Next = 0;
        Prev = 0;
    } else {
        head->Prev = this;
        Next = g_pMissileList;
        Prev = 0;
        g_pMissileList = this;
    }

    spellPtr = 0;
    Unknown00 = 1;
    EQPlayer** pp = &player;
    if (*pp != 0) {
        charPtr = (EQ_PC*)(*pp)->CharInfo;
        if (equip != 0) {
            dmg1 = equip->Damage;
            dmg2 = equip->Range;
            if ((char)equip->Magic & 1)
                flag20 = 1;
            if (weaponType == 0x0b && charPtr != 0) {
                EQ_Equipment* ammo = (EQ_Equipment*)(charPtr->Inventory[11]);   // the range slot, read as equipment with no Type test (as HandleAmmo and DoAttack read it)
                if (ammo != 0) {
                    char ammoSkill = (char)ammo->Skill;
                    if (ammoSkill == 5 || ammoSkill == 6) {
                        dmg1 += ammo->Damage;
                        dmg2 += ammo->Range;
                    }
                }
                EQPlayer* cb = charPtr->SpawnInfo;
                if (cb != 0 && cb->Type == 1)
                    dmg1 = dmg1 + dmg1;
            }
        } else {
            dmg1 = 2;
        }
        if (equip != 0 && equip->Skill != 9 &&
            (weaponType == 0x0d || weaponType == 0x0e)) {
            ((void (__cdecl*)(int, int, int*, int))EQ_Character_CalculateDamageBonus)((int)charPtr, (int)equip,   // 0x004c3cef (called in this file's own 4-argument form)
                         (int*)((char*)&spellPtr + sizeof(int)), weaponType);
        }
    } else {
        charPtr = 0;
    }
    if (src != 0) {
        // ---- copy-from-source branch (0x00502673) ----
        Y = src->Y;
        X = src->X;
        Z = src->Z;
        Heading = src->Heading;
        ViewActorPitch = src->ViewActorPitch;
        MovementSpeedHeading = src->MovementSpeedHeading;
        MovementSpeedPitch = src->MovementSpeedPitch;
        Pitch = src->Pitch;
        MovementSpeed = src->MovementSpeed;
        MovementSpeedY = src->MovementSpeedY;
        MovementSpeedX = src->MovementSpeedX;
        MovementSpeedZ = src->MovementSpeedZ;
        ShooterId = src->ShooterId;
        TargetId = src->TargetId;
        ItemId = src->ItemId;
        Offense = src->Offense;
        DamageOrSpellId = src->DamageOrSpellId;
        Light = src->Light;
        Weight = src->Weight;
        Range = src->Range;
        ItemSkill = src->ItemSkill;
        SkillUsed = src->SkillUsed;
        strcpy(ActorDef, src->ActorDef);  // 0x005c63c0
        ActorInfo = new EQPMInfo(ActorDef);

        unsigned short w40 = src->ShooterId;
        int v;
        if (w40 > 0 && w40 < 0x1388) v = (int)g_EntityArray[w40]; else v = 0;
        ActorInfo->MissileShooter = (EQPlayer*)v;
        unsigned short w42 = src->TargetId;
        EQPlayer* followTarget;
        if (w42 > 0 && w42 < 0x1388) followTarget = g_EntityArray[w42]; else followTarget = 0;
        ActorInfo->Following = followTarget;
        ActorInfo->Unknown300 = 0;

        ActorInfo->FloorZ = g_pDisplay->GetFloorHeight(Y, X, Z); // 0x004b395c
        if (ActorInfo->FloorZ == (-1.0e+27f))   // 0x005e76f4
            ActorInfo->FloorZ = 1.0f;
        spell = spellPtr;
        ActorInfo->Sounds[0] = 0;
        ActorInfo->Unknown2FC = 0.0f;
        ActorInfo->IsAffectedByGravity = 0;
        goto tail;
    }

    // ====== build-new branch (src == 0) 0x005027ef ======
    ShooterId = player->SpawnId;
    TargetId = targetId;
    if (targetId > 0) {
        if (targetId < 0x1388) target = g_EntityArray[targetId];
        else target = 0;
    }

    if (name != 0) {
        strcpy(ActorDef, name);  // 0x005c63c0
        Weight = equip->Weight;
    } else {
        strcpy(ActorDef, &equip->IDFile[0]);  // 0x005c63c0
        Weight = equip->Weight;
    }

    Light = equip->Light;
    ItemId = equip->ID;
    if (flag20 != 0)
        ItemId |= 0xffff8000;

    DamageOrSpellId = dmg1;
    if (equip->Skill == 9)
        DamageOrSpellId = (short)equip->SpellIdEx;

    if (weaponType == 0x0b) {
        Range = (unsigned char)dmg2;
        char et = (char)equip->Skill;
        if (et != 0 && ((unsigned char)et <= 1 || (unsigned char)et > 3))
            ItemSkill = et;
        else
            ItemSkill = 7;
    } else {
        Range = 0;
        ItemSkill = equip->Skill;
    }

    {
        EQPlayer* pm = player;
        SkillUsed = pm->SkillUsed(ItemSkill); // 0x0050ba7e
        if (ItemSkill == 9) {
            Offense = charPtr->Level;
        } else if (player->CharInfo != 0) {
            if (ItemSkill == 0x16)
                SkillUsed = equip->AttackDelay;
            Offense = charPtr->offense(SkillUsed); // 0x004b9dda
        } else {
            Offense = 0;
        }
    }

    MovementSpeedY = player->MovementSpeedY;
    MovementSpeedX = player->MovementSpeedX;
    MovementSpeedZ = player->MovementSpeedZ;
    Y = player->Y;
    X = player->X;

    {
        int t = player->Race;
        switch (t) {
        case RACE_LAVA_DRAGON:
        case RACE_WURM:
        case RACE_GHOST_DRAGON:
            Z = player->Z + 2.0f;
            break;
        default:
            {
                float mh = player->ModelHeightOffset * 0.5f;
                Z = mh + player->Z;
            }
            break;
        }
    }

    if (player != 0 && Range != 0) {
        if (player->AimAtTarget(target, this) != 2) { // 0x00507f3f
            Heading = player->Heading;
            Pitch = player->Pitch;
            ViewActorPitch = player->Pitch;
        }
    }

    if (ItemSkill == 9 && IsValidSpellIndex(DamageOrSpellId)) {   // 0x004d79ea
        if (DamageOrSpellId >= 0 && DamageOrSpellId < 0xfa0)
            spell = g_pSpellManager->Spells[DamageOrSpellId];
        else
            spell = g_pSpellManager->DefaultSpell;
        spellPtr = spell;
        if (spell != 0 && target != 0) {
            unsigned char a = spell->TargetType;
            if (a == 8 || a == 0x15 || a == 0x1c || a == 0x17 || a == 0x16) {
                Y = target->Y;
                X = target->X;
                Z = target->Z;
            }
        }
    }

    if (Range != 0) {
        Y = t3dFloatFastCosine(Heading) * 1.5f + Y;   // 0x007f9990; 0x005e4f50
        X = t3dFloatFastSine(Heading) * 1.5f + X;   // 0x007f9994; 0x005e4f50
    }

    ActorInfo = new EQPMInfo(ActorDef);
    ActorInfo->Following = target;
    ActorInfo->MissileShooter = player;
    ActorInfo->Unknown300 = 1;
    shouldSend = 1;
    ActorInfo->FloorZ = player->ActorInfo->FloorZ;
    MovementSpeedHeading = 0.0f;
    MovementSpeedPitch = 0.0f;
    if (Range == 0) {
        MovementSpeed = 1.0f;
        ActorInfo->Unknown2FC = 0.0f;
    } else {
        unsigned char sk = ItemSkill;
        if (sk != 9) {
            if (sk == 0x11 || (sk > 0x1a && sk <= 0x1c)) {
                ViewActorPitch = ViewActorPitch + 128.0f;
                ActorInfo->Unknown2FC = 0.0f;
                MovementSpeed = 4.0f;
                goto after_f20;
            } else {
                MovementSpeedPitch = -20.0f;
                MovementSpeed = 2.5f;
                ActorInfo->Unknown2FC = 0.0f;
            }
        } else {
            MovementSpeed = 1.5f;
            if (DamageOrSpellId == 0x35b)
                MovementSpeed = 0.8f;
            ActorInfo->Unknown2FC = 0.0f;
        }
    }
after_f20:
    ActorInfo->IsAffectedByGravity = 0;
    if (Range == 0) {
        int t = player->Race;
        switch (t) {
        case RACE_LAVA_DRAGON:
        case RACE_WURM:
        case RACE_GHOST_DRAGON:
            MovementSpeedY = MovementSpeedY * 3.5f;
            MovementSpeedX = MovementSpeedX * 3.5f;
            MovementSpeedZ = MovementSpeedZ * 3.5f;
            break;
        }
    }

    {
        if (ItemSkill == 9) {
            if (IsValidSpellIndex(DamageOrSpellId)) {   // 0x004d79ea
                if (DamageOrSpellId >= 0 && DamageOrSpellId < 0xfa0)
                    spell = g_pSpellManager->Spells[DamageOrSpellId];
                else
                    spell = g_pSpellManager->DefaultSpell;
            } else {
                spell = spellPtr;
            }
            if (spell != 0) {
                if (spell->SpellAffectIndex(0x4c)) // 0x004d79c8
                    shouldSend = 0;
            }
        } else {
            spell = spellPtr;
        }
        if (Range == 0)
            shouldSend = 0;
        if (spell != 0) {
            unsigned char a = spell->TargetType;
            if (a == 8 || a == 0x1c || a == 0x15 || a == 0x17 || a == 0x16) {
                MovementSpeed = 0.0f;
                MovementSpeedY = 0.0f;
                MovementSpeedX = 0.0f;
                MovementSpeedZ = 0.0f;
            }
        }
        if (passed_solo == 0 && passed_tutorial == 0 && shouldSend) {
            send_message(&g_world, OP_Projectile, this, 0x70, 1);   // 0x0054e51a
        }
    }

tail:
    // ---- shared tail (0x00502c07): velocity clamp on MovementSpeedY,MovementSpeedX,MovementSpeedZ ----
    float k = 0.0f;   // 0x005e6f4c
    float v;
    v = MovementSpeedY;
    if (v < k) { if (-MovementSpeedY < *(float*)0x005e3c94) MovementSpeedY = 0.0f; }
    else       { if ( MovementSpeedY < *(float*)0x005e3c94) MovementSpeedY = 0.0f; }
    v = MovementSpeedX;
    if (v < k) { if (-MovementSpeedX < *(float*)0x005e3c94) MovementSpeedX = 0.0f; }
    else       { if ( MovementSpeedX < *(float*)0x005e3c94) MovementSpeedX = 0.0f; }
    v = MovementSpeedZ;
    if (v < k) { if (-Vz(this) < *(float*)0x005e3c94) MovementSpeedZ = 0.0f; }
    else       { if ( Vz(this) < *(float*)0x005e3c94) MovementSpeedZ = 0.0f; }

    ActorInfo->ActorInstance = 0;
    {
    float scale = 1.0f;
    int animId;
    if (spell != 0) {
        animId = spell->CastingAnim;
        if (animId == 0xfe) { if (Range != 0) goto L_c4e; goto L_msg; }
    } else {
        animId = GetAnimNum(SkillUsed, ItemSkill,   // 0x004f29e9
                              Range, &scale);
        if (animId == 0xfe) { if (Range != 0) goto L_c4e; goto L_msg; }
    }

    {
        if (scale < *(float*)0x005e3c94) { g_0x007b9644 = 1; scale = 1.0f; }
        else                      { g_0x007b9644 = 1; }
        CDisplay* disp = g_pDisplay;
        ((disp)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(ActorInfo->MissileShooter, animId, 1, 0, scale, 1);   // 0x004d933a (overload selected, then re-typed: the caller's int last argument kept)
        g_0x007b9644 = 0;
    }
skipAnim:
    if (Range != 0) goto L_c4e;
    goto L_msg;

L_c4e:
    {
        g_0x007b9644 = 1;
        CDisplay* disp = g_pDisplay;
        unsigned int dur = (unsigned int)disp->CalcAnimLength(ActorInfo->MissileShooter, animId);
        unsigned int ms = (unsigned int)((double)dur * g_0x005e8d20);
        if (ms < 1) ms = 0x5dc;
        ActorInfo->MissileAnimationEndTime = EqGetTime() + ms;
        g_0x007b9644 = 0;
        goto L_end;
    }
L_msg:
    if ((char)ActorInfo->Unknown300 != 0 &&
               passed_solo == 0 && passed_tutorial == 0 && animId != 0xfe) {
        void* obj = ActorInfo->MissileShooter;
        Animation_Struct msg;   // message 0x40A1: the shooter's attack animation and its speed
        unsigned short w94 = ((EQPlayer*)obj)->SpawnId;
        msg.action = animId;
        msg.spawnid = w94;
        *(int*)&msg.anim_speed = *(int*)&scale;   // the float's bits, copied as an int
        send_message(&g_world, OP_Animation, &msg, sizeof(msg), 1);   // 0x0054e51a
    }
L_end: ;
    }

    {
        if (ActorInfo->MissileShooter != 0) {
            ActorInfo->CastStartY = ActorInfo->MissileShooter->Y;
            ActorInfo->CastStartX = ActorInfo->MissileShooter->X;
        } else {
            ActorInfo->CastStartY = Y;
            ActorInfo->CastStartX = X;
        }
    }

    LeaveCriticalSection(&g_0x0078bd00);
}
