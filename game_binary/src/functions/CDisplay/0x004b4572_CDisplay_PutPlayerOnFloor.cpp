// 0x004b4572 CDisplay_PutPlayerOnFloor
#include <stddef.h>   // offsetof
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004b4572
void CDisplay::PutPlayerOnFloor(EQPlayer* e) {
    float sub = e->Z - e->ModelHeightOffset;
    EQPMInfo** ap = &e->ActorInfo;
    EQPMInfo* a = *ap;
    if (sub < a->FloorZ)
        // Left on purpose (measured): this second ModelHeightOffset read goes through &e->ActorInfo, as the bytes do;
        // written e->ModelHeightOffset (either operand order) the compiler shares one address for both reads and the code differs.
        e->Z = *(float*)((char*)ap + (offsetof(EQPlayer, ModelHeightOffset) - offsetof(EQPlayer, ActorInfo))) + a->FloorZ;
}
