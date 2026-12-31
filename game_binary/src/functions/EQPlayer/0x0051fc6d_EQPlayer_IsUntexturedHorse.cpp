#include <string.h>  // strcmp (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names

// 0x0051fc6d EQPlayer_IsUntexturedHorse
#include "EQPlayer.h"
#include "EQPMInfo.h"
struct Proto_0x0051fc6d {
    char pad[0x8];
    char ActorDef;
};
bool EQPlayer::IsUntexturedHorse() const   // 0x0051fc6d
{
    if (Race == RACE_HORSE) {
        if (ActorInfo) {
            Proto_0x0051fc6d *proto = ((Proto_0x0051fc6d*)ActorInfo->Prototype);
            if (proto) {
                if (strcmp(&proto->ActorDef, "HUM_ACTORDEF") == 0)  // 0x005c6940; 0x00604e80
                    return 1;
            }
        }
    }
    return 0;
}
