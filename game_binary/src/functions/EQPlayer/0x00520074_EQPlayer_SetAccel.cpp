extern const float g_0x005e8d64;   // 0x005e8d64 .rdata 0.03f (const: the binary holds it in .rdata; defined in EQPlayer_data.cpp)
// 0x00520074 EQPlayer_SetAccel
extern "C" int g_0x007d01dc;

static __forceinline float sa_getft() { return *(float*)&g_0x007d01dc; }
#include "EQPlayer.h"
#include "EQPMInfo.h"
void EQPlayer::SetAccel(float targetSpeed, int ignoreRiderCheck)   // 0x00520074
{
    if (targetSpeed == MovementSpeed)
        return;
    if (ignoreRiderCheck == 0 && ActorInfo != 0 && (int)ActorInfo->Rider != 0) {
        if (targetSpeed > MovementSpeed) {
            float accel = sa_getft() * 0.02f + MovementSpeed;   // 0x005e8510
            MovementSpeed = accel;
            if (accel <= targetSpeed)
                return;
        } else {
            float decel = MovementSpeed - sa_getft() * g_0x005e8d64;
            MovementSpeed = decel;
            if (decel >= targetSpeed)
                return;
        }
    }
    MovementSpeed = targetSpeed;
}
