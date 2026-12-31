
// 0x004b3dcb CDisplay_DoSwimJump
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
class EQPlayer;
void __cdecl push_along_heading(EQPlayer* entity, float movementMagnitude);   // definer's C++ declaration; 0x0054e4e5



// 0x004b3dcb
void CDisplay::DoSwimJump(EQPlayer* entity, char isJumping) {
    if (entity == 0) return;
    int actor = (int)entity->ActorInfo;
    EQPMInfo** pActor = &entity->ActorInfo;
    if (actor == 0) return;
    if (GameTimeMs <= ((EQPMInfo*)actor)->NextSwimJumpTime) return;
    ((EQPMInfo*)actor)->NextSwimJumpTime = GameTimeMs + 0x5dc;
    actor = (int)*pActor;
    if (isJumping == 0) return;
    if (GetEnvironment(entity) == 0) return;
    float height = ((EQPMInfo*)actor)->SwimJumpHeightModifier;
    entity->MovementSpeedZ += height * 3.0f;   // 0x005e8594
    push_along_heading(entity, 0.5f);   // 0x0054e4e5; 0x005e60ec
}
