extern int g_0x0063be88; // best guess: pTargetSwitch_ptr_
#include "EQMisc.h"   // StartWorldDisplayZoneIndex
#include "EQ_Character.h"   // the constants this file now names
extern int g_0x007b9648; // best guess: EQ_ZONE_ID
// 0x004b36ba CollsnCallbackForFloor
// Mac (__Z22CollsnCallbackForFloorPmS_f) and PPC (CollsnCallbackForFloor__FPUlPUlf) name it as our code does, a free function of
// three arguments; the file name and the label were ours, IsCollisionValid. It is the collision callback GetFloorHeight
// 0x004b395c and GetPlayerFloorHeight 0x004b3a84 pass (a free function, not a CDisplay member).

#include "EQGfx_Dx8.h"   // t3dGetActorUserData

#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQSwitch.h"

int __cdecl CollsnCallbackForFloor(int* collisionObject, EQPlayer* playerObject, float collisionHeight)   // 0x004b36ba; (playerObject was int*)
{
    int result = 0;
    EQPlayer* validPlayer = 0;
    int* objectInfo;
    unsigned char b, b2;
    short s;
    float fv;

    if ((unsigned)playerObject > 0x10 && (char)playerObject->StructType == 3)
        validPlayer = playerObject;

    if (collisionObject == (int*)g_0x0063be88) goto done;
    result = 1;
    if (*collisionObject != 0x18) goto done;
    if (validPlayer == 0) goto done;
    if (collisionObject == (int*)validPlayer) { result = 0; goto done; }

    objectInfo = (int*)t3dGetActorUserData((int)collisionObject);   // 0x007f99d0
    if ((unsigned)objectInfo <= 0x10) goto done;

    if (((EQSwitch*)objectInfo)->ObjectType == 5) {   // the actor's user data is a switch
        b = ((EQSwitch*)objectInfo)->SwitchType;
        if (b == 0x46) {
            if (StartWorldDisplayZoneIndex == 0x3b) {   // 0x007b9648
                fv = validPlayer->Height;
                if (fv + 2.0f > collisionHeight)   // 0x005e84e0
                    validPlayer->ActorInfo->CurrentSwitch = (EQSwitch*)objectInfo;
            } else {
                result = 0;
            }
        }
        else if (b > 7 && (b < 0x3c || b > 0x4d)) {
            fv = validPlayer->Height;
            if (fv + 2.0f > collisionHeight)   // 0x005e84e0
                validPlayer->ActorInfo->CurrentSwitch = (EQSwitch*)objectInfo;
            b2 = ((EQSwitch*)objectInfo)->SwitchType;
            if (b2 < 0x73 && b2 != 0x32 && b2 != 0x33) {
            } else {
                result = 0;
            }
        }
        else {
            result = 0;
        }
    }
    else if ((char)((EQPlayer*)objectInfo)->StructType == 3) {   // a spawn
        if ((EQPlayer*)objectInfo != validPlayer) {
            s = (short)((EQPlayer*)objectInfo)->Race;
            if (s == RACE_SHIP || s == RACE_LAUNCH || s == (short)RACE_BOAT || s == RACE_GHOST_SHIP)
                validPlayer->ActorInfo->AttachedEntity = (EQPlayer*)objectInfo;
            else
                result = 0;
        }
    }
done:
    return result;
}
