#include "EQMisc.h"   // StartWorldDisplayZoneIndex
#include "Packets.h"   // the constants this file now names
extern int g_0x007b9648; // ZoneID
// 0x004bfe16 EQ_Character_TakeFallDamage
// Modeled on solved twin 0x004c0e32 EQ_Character_ProcessEnvironment (same EnvDmg + ApplyDamage)

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" float g_0x005e577c; // 0.01f

extern "C" void send_message(int world, int op, int a, int b, int c);   // 0x0054e51a; send_message/OpCode
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy

struct EQDmgInfo {   // label: the first 0x20 bytes of the 0x4046 record (Packets.h Action_Struct, field names from it); a full Action_Struct (0x24) would change this frame
    short target;       // 0x00
    short source;              // 0x02
    short level;              // 0x04
    int   base_damage;      // 0x08
    float force;              // 0x0c
    float hit_heading;              // 0x10
    float pushup_angle;              // 0x14
    char  type;       // 0x18
    char  pad19[5];         // 0x19
    short spell;   // 0x1e
};

#include "EQ_Character.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004bfe16

// It keeps short: int, as MMOBUGS's list declares it, changes 2 of its own bytes (tried, 0 of 4).
short EQ_Character::TakeFallDamage(float fallDistance)
{
    int unused;
    float calculatedDamage;
    short finalDamage;
    int encVal;
    float encMod;
    float adjustedFallDistance;

    calculatedDamage = 0.0f;
    finalDamage = 0;
    encVal = ((short)cur_encumbrance());
    encMod = encVal * g_0x005e577c;
    *((char*)&unused + 1) = 0;
    adjustedFallDistance = encMod + fallDistance - 1.5f;   // 0x005e4f50
    if (adjustedFallDistance >= 9.0f) {   // 0x005e8580
        finalDamage = 0x4e20;
    } else {
        if (adjustedFallDistance > 0.0f) {   // 0x005e6f4c
            int rawDamage = (int)((calculatedDamage = adjustedFallDistance * 10.0f) * adjustedFallDistance);
            if ((short)rawDamage > 0) {
                if (IHaveSkill(SKILL_SAFE_FALL)) {   // 0x004bfff5
                    int safeFallValue = Skills[SKILL_SAFE_FALL];
                    int safeFallBonus = 0;
                    int ability = GetAbility(0x7a);
                    if (SpawnInfo != 0 && (int)SpawnInfo->ActorInfo != 0 && ability != 0) {
                        if (ability == 1) safeFallBonus = 10;
                        else if (ability == 2) safeFallBonus = 0x14;
                        else if (ability == 3) safeFallBonus = 0x1e;
                        safeFallValue += (safeFallBonus * safeFallValue) / 100;
                    }
                    rawDamage -= safeFallValue;
                    send_message((int)&g_world, OP_SafeFallSuccess, 0, 0, 1);   // 0x0054e51a
                }
                finalDamage = (short)rawDamage;
                if ((short)rawDamage > 0) goto LAB_ff2a;
            }
            finalDamage = 0;
        }
    }
LAB_ff2a:
    EQPlayer* spawn = SpawnInfo;
    if (spawn != 0 && (int)(spawn)->ActorInfo != 0 &&
        (int)(spawn)->ActorInfo->Mount != 0 && finalDamage < 200) {
        finalDamage = 0;
    }
    if (SpawnInfo != 0) {
        if (StartWorldDisplayZoneIndex == 0x97) {   // 0x007b9648
            finalDamage = 0;
        }
    }
    if (finalDamage > 0) {
        EQTRACE((int)"Ouch! %d points of damage from falling (vz = %f dam_mod = %f d_v = %f weight_m = %f dvel_tot = %f)\n", finalDamage, spawn->MovementSpeedZ,   // 0x00402314; 0x00606738
                     calculatedDamage, fallDistance, encMod, adjustedFallDistance);
        EQDmgInfo dmg;
        dmg.target = (short)SpawnInfo->SpawnId;
        dmg.source = 0;
        dmg.force = 0.0f;
        dmg.level = 0;
        dmg.spell = -1;
        dmg.hit_heading = 0.0f;
        dmg.pushup_angle = 0.0f;
        int dmgInt = finalDamage + (int)((char*)&unused - (char*)&unused);
        dmg.base_damage = dmgInt;
        dmg.type = (char)0xfc;
        finalDamage = (short)((int)ApplyDamage(dmgInt, (Action_Struct*)((int)&dmg), 1, -1, 1));
    }
    return finalDamage;
}
