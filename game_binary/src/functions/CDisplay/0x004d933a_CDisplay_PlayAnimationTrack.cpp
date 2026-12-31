
// 0x004d933a CDisplay_PlayAnimationTrack

#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
#pragma optimize("y", off)
// 0x004d933a
void CDisplay::PlayAnimationTrack(EQPlayer* entity, int animId, int isLooping, int blendMode, float speedMul, float blendTime) {
    char flags[4];
    flags[0] = 0;
    if (entity) {
        EQPMInfo* actor = entity->ActorInfo;
        if (actor) {
            int sub = (int)(actor)->Prototype;
            if (sub) {
                if (*(char*)(sub + 0x3b0)) {
                    flags[0] = (char)entity->AnimVariation;
                }
                PlayAnimationTrack(entity, animId, isLooping, blendMode, speedMul, *(int*)&blendTime, *(int*)flags);
            }
        }
    }
}
#pragma optimize("y", on)
