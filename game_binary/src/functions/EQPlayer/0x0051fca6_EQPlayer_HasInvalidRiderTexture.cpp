// 0x0051fca6 EQPlayer_HasInvalidRiderTexture
#include "EQPlayer.h"
#include "EQPMInfo.h"
struct SubInfo_0x0051fca6 {
    char pad[0x3b0];
    char IsLuclinModel;
};
bool EQPlayer::HasInvalidRiderTexture() const   // 0x0051fca6
{
    if (ActorInfo) {
        SubInfo_0x0051fca6 *proto = ((SubInfo_0x0051fca6*)ActorInfo->Prototype);
        if (proto) {
            if (proto->IsLuclinModel == 0)
                return 1;
        }
    }
    return 0;
}
