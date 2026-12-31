extern const double g_0x005e8c78;   // 0x005e8c78 .rdata 0.125 (FMUL constant (double); const: the binary holds it in .rdata; defined in EQ_PC_data.cpp)
// 0x004d0568 EQ_PC_ProcessAirSupply thiscall, this=ESI, /Os, zero cache EBX


extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (cdecl) -- own pick-any copy


struct DamageInfo_aps {   // label: the first 0x20 bytes of the 0x4046 record (Packets.h Action_Struct, field names from it); a full Action_Struct (0x24) would change this frame
    short target;          // +0x00
    short source;                 // +0x02
    short level;                 // +0x04
    int   base_damage;        // +0x08
    float force;                 // +0x0c
    float hit_heading;                 // +0x10
    float pushup_angle;                 // +0x14
    char  type;          // +0x18
    char  pad19[5];            // +0x19
    short spell;       // +0x1e
};

#include "EQ_PC.h"
#include "EQPlayer.h"
// 0x004d0568

void EQ_PC::ProcessAirSupply()
{
    int maxHP;
    int unused;
    *((char*)&unused + 1) = 0;
    if (SpawnInfo == 0) {
        EQTRACE((int)"me is NULL in ProcessAirSupply()\n");   // 0x00402314; 0x00607514
    } else if (SpawnInfo->Type == 0) {
        if (CanIBreathe() == 1) {
            AirSupply = ((short)MaxAirSupply());
        } else if (AirSupply >= 1) {
            AirSupply = AirSupply - 1;
        } else {
            AirSupply = 0;
            maxHP = Max_HP((unsigned char)SpawnInfo->Type);
            short dmg = (short)((double)maxHP * g_0x005e8c78);
            if (dmg > 0) {
                DamageInfo_aps info;
                info.target = (short)SpawnInfo->SpawnId;
                info.spell = -1;
                info.force = 0.0f;
                info.hit_heading = 0.0f;
                info.pushup_angle = 0.0f;
                info.source = 0;
                info.level = 0;
                int dmgInt = dmg + (int)((char*)&unused - (char*)&unused);
                info.base_damage = dmgInt;
                info.type = (char)-5;
                ApplyDamage(dmgInt, (Action_Struct*)((int)&info), 1, -1, 1);
            }
        }
    }
}
