// 0x0049ef83 r3dCreateActorEx  __cdecl
// A free function of CDisplay's file (Mac __Z16r3dCreateActorEx..., PPC: free, as ours): it sits in CDisplay's run, between its
// constructor 0x0049ec7e and destructor 0x0049f1e6, and its one caller is CDisplay::CreatePlayerActor 0x004adf2c.

#include <string.h>  // memcpy (the real C runtime header)
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "EQMisc.h"   // g_ZoneInfo
typedef int (__cdecl *CreateActorFunc)(int, int, int, float*, void*, int, float, float, int, int);

#include "EQGfx_Dx8.h"   // t3dCreateActorEx


#include "EQPlayer.h"
#include "EQ_PC.h"

// 0x0049ef83 r3dCreateActorEx
void* __cdecl r3dCreateActorEx(int graphicsContext, int actorDefId, int flags, float* position,   // 0x0049ef83
                           void* collisionInfo, int param6, float param7, float boundingRadius,
                           int param9, int param10, EQPlayer* entityPtr)
{
    float backup[7];      // [EBP-0x20]
    int positionChanged;  // [EBP-0x4]
    float* positionPtr;
    CreateActorFunc createActorFunc;
    int actorInstance;

    positionPtr = position;
    positionChanged = 0;
    memcpy(backup, position, 0x1c);  // 0x005c6c50
    createActorFunc = t3dCreateActorEx;   // 0x007f98b4
    actorInstance = createActorFunc(graphicsContext, actorDefId, flags, position, collisionInfo, param6, param7, boundingRadius, param9, param10);
    if (actorInstance == 0) {
        position = (float*)0x0;
        positionChanged = 1;
        *positionPtr = *positionPtr - 5.0f;
        do {
            actorInstance = createActorFunc(graphicsContext, actorDefId, flags, positionPtr, collisionInfo, param6, param7, boundingRadius, param9, param10);
            if (actorInstance != 0) goto LAB;
            position = (float*)((int)position + 1);
            *positionPtr = *positionPtr + 1.0f;
        } while ((int)position < 10);

        *positionPtr = backup[0];
        position = (float*)0x0;
        positionPtr[1] = positionPtr[1] - 5.0f;
        do {
            actorInstance = createActorFunc(graphicsContext, actorDefId, flags, positionPtr, collisionInfo, param6, param7, boundingRadius, param9, param10);
            if (actorInstance != 0) goto LAB;
            position = (float*)((int)position + 1);
            positionPtr[1] = positionPtr[1] + 1.0f;
        } while ((int)position < 10);

        *positionPtr = backup[0];
        position = (float*)0x0;
        positionPtr[1] = backup[1];
        positionPtr[2] = positionPtr[2] - 5.0f;
        do {
            actorInstance = createActorFunc(graphicsContext, actorDefId, flags, positionPtr, collisionInfo, param6, param7, boundingRadius, param9, param10);
            if (actorInstance != 0) goto LAB;
            position = (float*)((int)position + 1);
            positionPtr[2] = positionPtr[2] + 1.0f;
        } while ((int)position < 10);

        position = (float*)0x0;
        *positionPtr = backup[0] - 5.0f;
        positionPtr[1] = backup[1] - 5.0f;
        positionPtr[2] = backup[2] - 5.0f;
        do {
            actorInstance = createActorFunc(graphicsContext, actorDefId, flags, positionPtr, collisionInfo, param6, param7, boundingRadius, param9, param10);
            if (actorInstance != 0) goto LAB;
            position = (float*)((int)position + 1);
            *positionPtr = *positionPtr + 1.0f;
            positionPtr[1] = positionPtr[1] + 1.0f;
            positionPtr[2] = positionPtr[2] + 1.0f;
        } while ((int)position < 10);

        *positionPtr = g_ZoneInfo.SafeCoordsY;   // 0x0079896C
        positionPtr[1] = g_ZoneInfo.SafeCoordsX;   // 0x00798970
        positionPtr[2] = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
        actorInstance = createActorFunc(graphicsContext, actorDefId, flags, positionPtr, collisionInfo, param6, param7, boundingRadius, param9, param10);
        if (actorInstance == 0) {
            return (void*)actorInstance;
        }
    }
LAB:
    if (entityPtr != 0 && positionChanged != 0) {
        entityPtr->Y = *positionPtr;
        entityPtr->X = positionPtr[1];
        entityPtr->Z = positionPtr[2];
        EQ_PC* charInfo = (EQ_PC*)entityPtr->CharInfo;
        if (charInfo != 0) {
            charInfo->ZoneEnterY = entityPtr->Y;
            charInfo->ZoneEnterX = entityPtr->X;
            charInfo->ZoneEnterZ = entityPtr->Z;
        }
    }
    return (void*)actorInstance;
}
