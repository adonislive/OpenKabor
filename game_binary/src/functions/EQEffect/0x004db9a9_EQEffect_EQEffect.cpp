#include <string.h>  // memcpy, strcpy (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CDisplay.h"
// 0x004db9a9 EQEffect::EQEffect
// __thiscall ctor returning this; this=ESI; RET 0x30 (12 stack params)

#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" {
}

struct EQEffect;

extern "C" EQEffect*     g_0x007f94b4;   // g_pEffectList (EQEffect.h), kept by address on purpose: this file defines its own struct EQEffect, which clashes with EQEffect.h (C2011, measured); pinstEQEffect (list head)

struct EQEffect {
    float x;            // 0x00
    float y;            // 0x04
    float z;            // 0x08
    float fc;           // 0x0c
    float f10;          // 0x10
    float f14;          // 0x14
    float f18;          // 0x18
    float f1c;          // 0x1c
    float f20;          // 0x20
    float f24;          // 0x24
    float f28;          // 0x28
    float f2c;          // 0x2c
    char  name[0x20];   // 0x30
    EQEffect* prev;     // 0x50
    EQEffect* next;     // 0x54
    int   f58;          // 0x58
    int   f5c;          // 0x5c
    int   f60;          // 0x60 actor
    int   f64;          // 0x64 light
    float f68;          // 0x68
    int   f6c;          // 0x6c
    int   f70;          // 0x70
    int   f74;          // 0x74
    short f78;          // 0x78
    short f7a;          // 0x7a
    short f7c;          // 0x7c

    EQEffect(EQEffect* copyFromExisting, char* effectName, short effectType,   // 0x004db9a9 the ctor (file label EQEffect_EQEffect)
                   float* position, int parentId, int sourceId, char* tintColor,
                   float tintIntensity, short headingOffset, short pitchOffset,
                   float baseSize, float scaleFactor);
};

// 0x004db9a9
EQEffect::EQEffect(EQEffect* copyFromExisting, char* effectName, short effectType,
                         float* position, int parentId, int sourceId, char* tintColor,
                         float tintIntensity, short headingOffset, short pitchOffset,
                         float baseSize, float scaleFactor) {
    if (g_0x007f94b4 == 0) {
        g_0x007f94b4 = this;
        next = 0;
        prev = 0;
    } else {
        g_0x007f94b4->prev = this;
        next = g_0x007f94b4;
        prev = 0;
        g_0x007f94b4 = this;
    }

    f64 = 0;

    if (copyFromExisting == 0) {
        int zPosition;
        f58 = parentId;
        f7c = effectType;
        sprintf(name, "%s_ACTORDEF", effectName);  // 0x005c5f6c; 0x00609364
        x = position[0];
        y = position[1];
        zPosition = *(int*)(position + 2);
        f10 = 0.0f;
        *(int*)&z = zPosition;
        f14 = 0.0f;
        f68 = baseSize;
        fc = 0.0f;
        f6c = *(int*)&tintIntensity;   // its 4 bytes as stored (the parameter is a float: 0x0052b73f passes values read from a float array)
        f18 = 0.0f;
        f1c = 0.0f;
        f78 = headingOffset;
        f20 = 0.0f;
        f7a = pitchOffset;
        f24 = 0.0f;
        f28 = 0.0f;
        f2c = 0.0f;
        if (effectType - 2 == 0) {
            float finalSize;
            float two = 2.0f;   // 0x005e84e0
            if (scaleFactor < two) scaleFactor = two;
            finalSize = two;
            if (baseSize != 0.0f) finalSize = baseSize;   // 0x005e6f4c
            f68 = finalSize;
            f14 = finalSize;
            f24 = (float)(int)headingOffset;
            f28 = (float)(int)pitchOffset;
        }
    } else {
        f58 = copyFromExisting->f58;
        f7c = copyFromExisting->f7c;
        strcpy(name, copyFromExisting->name);  // 0x005c63c0
        memcpy(this, copyFromExisting, 0x30);  // 0x005c6c50
        f68 = copyFromExisting->f68;
        f78 = copyFromExisting->f78;
        f7a = copyFromExisting->f7a;
        f6c = copyFromExisting->f6c;
    }

    f5c = sourceId;

    int actorId = ((g_pDisplay)->*(int (CDisplay::*)(char*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)(name, x, y, z, fc, f10, 0.0f, 1, 0);   // 0x004b0120 (CDisplay.h: the caller's float / int argument types kept)
    f60 = actorId;
    if (actorId == 0) {
        return;
    }
    g_pDisplay->SetActorUserData(actorId, 0); // 0x004af289
    g_pDisplay->SetActorScaleFactor(f60, scaleFactor, 0); // 0x004aa6ac

    if (tintColor != 0) {
        if (tintColor[0] == 0 && tintColor[1] == 0 && tintColor[2] == 0) {
            tintColor[0] = -1;
            tintColor[1] = -1;
            tintColor[2] = -1;
        }
        g_pDisplay->SetActorSpriteTint(tintColor, f60); // 0x004b3676
    }

    int t = EqGetTime();
    int et = (int)effectType;
    int timer;
    f74 = t;
    switch (et) {
    case 0:
        goto store0;
    case 1:
        f64 = g_pDisplay->CreateLight(6, 250.0f, x, y, z); // 0x004af3d5; 0x005e8cac
        timer = f74 + 0x2ee;
        goto storeT;
    case 2:
        if (f58 == 0) goto store0;
        timer = t + 2000;
        goto storeT;
    default:
        f70 = et + t;
        return;
    }
storeT:
    f70 = timer;
    return;
store0:
    f70 = 0;
    return;
}
