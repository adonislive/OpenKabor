#include <string.h>  // _strnicmp, strcpy, strlen, strcat, memset, _stricmp (the real C runtime header)
// 0x004b0120 CDisplay::CreateActor

#include "CDisplay.h"
#include "EQPlayer.h"
extern "C" char g_0x00605054[];   // IT

extern "C" int  UTF8_isdigit(char*, int);              // 0x00556124; UTF8_isdigit

#include "EQGfx_Dx8.h"   // t3dSetActorLocation, t3dGetPointerFromDictionary, t3dGetActorDefinitionDefaultInstance, t3dGetActorSprite, t3dGetObjectTag, t3dComputeActorDefinitionBoundingRadius, t3dCreateSphere, t3dCreateActorEx, t3dSet2DSpriteCurrentFrame, t3dDestroySphere

struct ActorLocation {
    int   x;        // +0x00
    int   y;        // +0x04
    int   z;        // +0x08
    int   heading;  // +0x0c
    int   pitch;    // +0x10
    float f14;      // +0x14
    int   f18;      // +0x18
};



#pragma optimize("y", off)
// 0x004b0120 CDisplay::CreateActor
// 0x004b0120
int CDisplay::CreateActor(char* actorDefName, int xPosition, int yPosition, int zPosition,
                          int heading, int pitch, float rotationSpeed, int allowFallback, float initialScale)
{
    int actorDef;
    int actor = 0;
    int savedFlag;
    CDisplay* dHome;
    dHome = this;
    savedFlag = *(int*)&initialScale;
    if (dHome->WorldDisplayStarted != 0) {

    ActorLocation loc;

    memset(&loc, 0, 0x1c);  // 0x005c6810
    loc.x = xPosition;
    loc.y = yPosition;
    loc.z = zPosition;
    loc.heading = heading;
    loc.pitch = pitch;
    loc.f14 = 0.0f;

    if (strlen(actorDefName) < 10 && _stricmp(actorDefName, "PLAYER_1") != 0)  // 0x005c69d0; 0x005ca3d0; 0x006050ac
        strcat(actorDefName, "_ACTORDEF");  // 0x005c63d0; 0x005fc574

    actorDef = t3dGetPointerFromDictionary(this->World, actorDefName);   // 0x007f9a24
    if (actorDef == 0) {
        if (allowFallback == 0)
            return 0;
        strcpy(actorDefName, "IT63_ACTORDEF");  // 0x005c63c0; 0x0060509c
        actorDef = t3dGetPointerFromDictionary(this->World, actorDefName);   // 0x007f9a24
        if (actorDef == 0) {
            strcpy(actorDefName, "RED_BLOB_ACTORDEF");  // 0x005c63c0; 0x00605088
            actorDef = t3dGetPointerFromDictionary(this->World, actorDefName);   // 0x007f9a24
            if (actorDef == 0)
                return 0;
        }
    }

    int validated = t3dGetActorDefinitionDefaultInstance(actorDef);   // 0x007f99bc
    if (validated == 0)
        return 0;

    char actorTag[256] = {0};
    int* sprite = (int*)t3dGetActorSprite(validated, 0, 0);   // 0x007f99cc
    if (sprite == 0) {
        t3dGetObjectTag(actorDef, actorTag);   // 0x007f9a20
        return 0;
    }

    initialScale = 1.0f;
    int* entity = (int*)g_pSelf;
    if (entity == 0)
        entity = (int*)g_pEntityList;
    int zoneId = entity != 0 ? (int)((EQPlayer*)entity)->ZoneId : 0;

    int four = 4;
    if (zoneId == 0x3c || zoneId == 0x43 || zoneId == 0x13 || zoneId == 0x37) {
        if (_strnicmp(actorDefName, "IT70", four) == 0 ||  // 0x005d6660; 0x00605060
            _strnicmp(actorDefName, "IT74", four) == 0)  // 0x005d6660; 0x00605080
            initialScale = 0.8f;
    } else {
        if (_strnicmp(actorDefName, "IT66", four) == 0)  // 0x005d6660; 0x00605078
            initialScale = 1.5f;
        else if (_strnicmp(actorDefName, "IT69", four) == 0)  // 0x005d6660; 0x00605070
            initialScale = 1.5f;
        else if (_strnicmp(actorDefName, "IT73", four) == 0)  // 0x005d6660; 0x00605068
            initialScale = 1.5f;
        else if (_strnicmp(actorDefName, "IT74", four) == 0)  // 0x005d6660; 0x00605080
            initialScale = 1.3f;
    }
    if (_strnicmp(actorDefName, "BBBOARD", 7) == 0)  // 0x005d6660; 0x00605058
        initialScale = 1.5f;

    float finalScale;
    t3dComputeActorDefinitionBoundingRadius(actorDef, &finalScale);   // 0x007f97dc
    finalScale = finalScale * initialScale;

    int defaultRotationValue = 0x2e;
    int* rotationParamPtr;
    if (_strnicmp(actorDefName, g_0x00605054, 2) == 0 &&  // 0x005d6660
        UTF8_isdigit(actorDefName + 2, 0) != 0)   // 0x00556124
    {
        if (_strnicmp(actorDefName, "IT66", four) != 0 &&  // 0x005d6660; 0x00605078
            _strnicmp(actorDefName, "IT69", four) != 0 &&  // 0x005d6660; 0x00605070
            _strnicmp(actorDefName, "IT70", four) != 0 &&  // 0x005d6660; 0x00605060
            _strnicmp(actorDefName, "IT73", four) != 0 &&  // 0x005d6660; 0x00605068
            _strnicmp(actorDefName, "IT74", four) != 0)  // 0x005d6660; 0x00605080
        {
            if (_strnicmp(actorDefName, "IT76", four) == 0)  // 0x005d6660; 0x0060504c
                savedFlag = 0;
            goto lab_03da;
        }
        if (rotationSpeed != 0.0f)   // 0x005e6f4c
            rotationParamPtr = (int*)t3dCreateSphere(rotationSpeed);   // 0x007f98d8
        else
            rotationParamPtr = &defaultRotationValue;
        goto lab_0404;
    }
lab_03da:
    rotationParamPtr = 0;
    if (savedFlag != 0)
        goto lab_0404;
lab_03e1:
    if (rotationSpeed != 0.0f)   // 0x005e6f4c
        rotationParamPtr = (int*)t3dCreateSphere(rotationSpeed);   // 0x007f98d8
    else
        rotationParamPtr = &defaultRotationValue;
lab_0404:
    float fs = finalScale;
    CDisplay* d = dHome;
    d->NearbyActorsTime = 0;
    actor = t3dCreateActorEx(d->World, actorDef, 0, (float*)&loc, rotationParamPtr, 0, initialScale, fs, 0, 0);   // 0x007f98b4
    if (actor != 0) {
        int* actorSprite = (int*)t3dGetActorSprite(actor, 0, 0);   // 0x007f99cc
        if (*actorSprite == 10)
            t3dSet2DSpriteCurrentFrame(actorSprite, 0);   // 0x007f9ab4
        t3dSetActorLocation(d->World, actor, (float*)&loc);   // 0x007f9ac4
    }
    if (rotationParamPtr != 0 && rotationParamPtr != &defaultRotationValue)
        t3dDestroySphere((int)rotationParamPtr);   // 0x007f9968

    }
    return actor;
}
#pragma optimize("", on)
