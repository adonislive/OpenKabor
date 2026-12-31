class EQPlayer;
extern const float g_0x005e8d54;   // 0x005e8d54 .rdata 472.0f (const; defined in EQPlayer_data.cpp)
// 0x00509e09 EQPlayer_CanIHitTarget

// Called functions
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
int __cdecl CastRay(EQPlayer* sourceEntity, float targetY, float targetX, float targetZ);   // definer's C++ declaration; 0x004f20db
class EQPlayer;
float __cdecl get_melee_range(EQPlayer* attacker, EQPlayer* target);   // definer's C++ declaration; 0x004f3898
extern "C" float __cdecl get_range_squared(EQPlayer*, EQPlayer*); // 0x004f3848; get_range_squared

// Globals
extern "C" float g_0x005e8d3c; // 350.0f

#include "EQPlayer.h"


#include "StringTable.h"


#include "CEverQuest.h"

#include "EQ_Character.h"
#include "EQMisc.h"   // token_string_to_client 0x004ef3bd
#include "EQPMInfo.h"
bool EQPlayer::CanIHitTarget(EQPlayer* target, float additionalRange)   // 0x00509e09
{
    int zero = 0;
    float maxHitAngle = 80.0f;

    if (CharInfo == (EQ_Character *)zero) {
        EQTRACE("My_Char is NULL in CanIHit()!\n");   // 0x00402314; 0x006101cc
    }
    else if (CharInfo->TotalSpellAffects(0x28, 1, (short *)zero) > 0) { // 0x004c6b6d
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_DIVINE_AURA_NO_ATK, (bool*)(zero))); // 0x007f9490; 0x00550efe
    }
    else if (target == this) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_TRY_ATTACKING_SOMEONE, (bool*)(zero)), 0xd, 1); // 0x007f9490; 0x00550efe
    }
    else if (target == (EQPlayer *)zero) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_MUST_FIRST_CLICK_ON_THE, (bool*)(zero)), 0xd, 1); // 0x007f9490; 0x00550efe
    }
    else {
        if (AllowedToAttack(target, -1) && // 0x0050996a
            ActorInfo != (void *)zero &&
            (int)ActorInfo->ActorInstance != zero &&
            target->ActorInfo != (void *)zero &&
            (int)target->ActorInfo->ActorInstance != zero) {
            float playerY = Y;
            float playerX = X;
            float targetY = target->Y;
            float targetX = target->X;

            if (CastRay(this, targetY, targetX, target->Z) == zero) {   // 0x004f20db
                token_string_to_client(CharInfo, (int)(STR_CANT_HIT_THEM), (int)(0xd), (short)(zero));
            }
            else {
                float meleeRange = get_melee_range(this, target) + additionalRange;   // 0x004f3898
                float rangeSq = get_range_squared(this, target);   // 0x004f3848
                if (rangeSq > meleeRange * meleeRange) {
                    token_string_to_client(CharInfo, (int)(STR_TARGET_TOO_FAR), (int)(0x12f), (short)(zero));
                }
                else {
                    float bearing = get_bearing(playerY, playerX, targetY, targetX);

                    if (bearing > g_0x005e8d54 && Heading < 40.0f) {   // 0x005e8d2c
                        bearing = Heading;
                    }
                    if (bearing < 40.0f && Heading > g_0x005e8d54) {   // 0x005e8d2c
                        bearing = Heading;
                    }

                    if (target->Type == (char)zero && Type == (char)zero) {
                        maxHitAngle = 256.0f;
                        if (bearing > g_0x005e8d3c && Heading < 150.0f) {   // 0x005e8c80
                            bearing = Heading;
                        }
                        if (bearing < 150.0f && Heading > g_0x005e8d3c) {   // 0x005e8c80
                            bearing = Heading;
                        }
                    }

                    float rawDiff = bearing - Heading;
                    float diff = (rawDiff < 0.0f) ? -rawDiff : rawDiff;   // 0x005e6f4c

                    if (diff > maxHitAngle) {
                        token_string_to_client(CharInfo, (int)(STR_CANT_SEE_TARGET), (int)(0xd), (short)(zero));
                    }
                    else {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
