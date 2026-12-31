#include "EQPlayer.h"
#include "EQMisc.h"   // g_CollisionsOn
#include "EQPMInfo.h"
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
extern int g_0x0063be88; // best guess: pTargetSwitch_ptr_
#include "EQGfx_Dx8.h"   // t3dGetActorUserData
// 0x0050418b CollisionCallbackForMove
// Mac __Z24CollisionCallbackForMovePmS_f, PPC CollisionCallbackForMove__FPUlPUlf; the old label and file name were
// CollsnCallbackForMove.
// Left on purpose (measured): it keeps (int, char*) though Mac and PPC give (unsigned long*, unsigned long*, float).
// With those (the body taking them into these two locals), CDisplay::MovePlayer 0x00504765, which declares it to pass its
// address, is 8 bytes longer, wherever its declaration sits (the link was 0 of 4 twice).
int __cdecl CollisionCallbackForMove(int collisionObj, char* collisionData) {   // 0x0050418b
    int result = 0;
    char* validData = 0;
    if (*collisionData == 3)
        validData = collisionData;
    if (g_CollisionsOn == 0)   // 0x0079856e
        return 0;
    if (collisionObj == g_0x0063be88)
        goto done;
    if (*(int*)collisionObj != 0x18) {
        result = 1;
        ((EQPlayer*)validData)->ActorInfo->LastCollisionType = 4;
        goto done;
    }
    {
        int actorType = t3dGetActorUserData(collisionObj);   // 0x007f99d0
        char typeVal = (char)actorType;
        if ((unsigned)actorType >= 0x11) {
            typeVal = *(char*)actorType;
            if (typeVal == 1) {
                ((EQPlayer*)validData)->ActorInfo->LastCollisionType = 1;
                goto done;
            }
        }
        result = 1;
        ((EQPlayer*)validData)->ActorInfo->LastCollisionType = typeVal;
    }
done:
    return result;
}
