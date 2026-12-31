// 0x004c0e32 EQ_Character_ProcessEnvironment
// Modeled on solved twin 0x004d0568 EQ_PC_ProcessAirSupply (same DamageInfo + ApplyDamage)

struct EnvDmg {   // label: the first 0x20 bytes of the 0x4046 record (Packets.h Action_Struct, field names from it); a full Action_Struct (0x24) would change this frame
    short target;        // 0x00  attackerId
    short source;  // 0x02  f02
    short level;        // 0x04  f04
    int   base_damage;    // 0x08
    float force;       // 0x0c  f0c
    float hit_heading;        // 0x10  f10
    float pushup_angle;    // 0x14  f14
    char  type;     // 0x18
    char  pad19[5];       // 0x19
    short spell;       // 0x1e  damageSpellId
};

#include "EQ_Character.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004c0e32

void EQ_Character::ProcessEnvironment()
{
    int unused;
    *((char*)&unused + 1) = 0;
    short damageAmount = 0;
    int damageType = 0xfa;

    EQPlayer* spawnInfo = SpawnInfo;
    unsigned char environment = spawnInfo->ActorInfo->BodyEnvironment;
    if (environment >= 3 && environment != 5) {
        if (environment == 3 || environment == 7) {
            int zoneId = (int)(spawnInfo)->ZoneId;
            damageAmount = 0x32;
            if (zoneId == 0xd9 || zoneId == 0xd4)
                damageAmount = 200;
            if (zoneId == 200) {
                int r = save_disease(Level);
                damageAmount = 100 - r / 3;
                damageType = 0xf4;
            } else {
                int r = save_fire(Level);
                damageAmount = damageAmount + r / -3;
            }
            if (damageAmount < 10)
                damageAmount = 10;
        }
        char bodyEnvironment = (char)SpawnInfo->ActorInfo->BodyEnvironment;
        if (bodyEnvironment == 4 || bodyEnvironment == 8) {
            damageType = 0xf6;
            int r = save_cold(Level);
            damageAmount = 0x32 - r / 3;
            if (damageAmount < 10)
                damageAmount = 10;
        }
        if (damageAmount > 0) {
            EnvDmg dmg;
            dmg.target = (short)SpawnInfo->SpawnId;
            dmg.source = 0;
            dmg.force = 0.0f;
            dmg.level = 0;
            dmg.spell = -1;
            dmg.hit_heading = 0.0f;
            dmg.pushup_angle = 0.0f;
            int dmgInt = damageAmount + (int)((char*)&unused - (char*)&unused);
            dmg.base_damage = dmgInt;
            dmg.type = (char)damageType;
            ApplyDamage(dmgInt, (Action_Struct*)((int)&dmg), 1, -1, 1);
        }
    }
}
