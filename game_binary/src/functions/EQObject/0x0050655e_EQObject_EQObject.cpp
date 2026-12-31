class EQPlayer;
#include "EQPlayer.h"
#include <string.h>  // _strnicmp, strcpy, strncmp (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CDisplay.h"
#include "EQPMInfo.h"
// 0x0050655e EQObject::EQObject
// Mac signature: EQObject::EQObject(EQObject*, EQPlayer*, char*, char*)

extern "C" {
}

struct EQObject;

extern "C" EQObject*       g_0x007f94ac;   // g_pObjectList (EQObject.h), kept by address on purpose: this file defines its own struct EQObject, which clashes with EQObject.h (C2011, measured); pinstEQObject
#include "EQGfx_Dx8.h"   // t3dSetActorUserData
extern "C" char string_GRASS[];   // 0x0060fcf0
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0


struct EQObject {
    unsigned char type;     // +0x00
    char       pad_01[3];
    EQObject*  prev;        // +0x04
    EQObject*  next;        // +0x08
    char       nameA[0x14]; // +0x0c (20 bytes)
    char       nameB[0x1c]; // +0x20 (28 bytes)
    float      scale;       // +0x3c
    float      m40;         // +0x40
    float      m44;         // +0x44
    float      m48;         // +0x48
    float      m4c;         // +0x4c
    float      m50;         // +0x50
    int        actor;       // +0x54

    EQObject(EQObject* src, EQPlayer* playerIn, char* nm1, char* nm2);   // 0x0050655e the ctor (Mac EQObject::EQObject(EQObject*, EQPlayer*, char*, char*))
};

// 0x0050655e
EQObject::EQObject(EQObject* src, EQPlayer* playerIn, char* nm1, char* nm2)
{
    EQPlayer* player = playerIn;   // the definer's view of the player
    int  result;
    char actorDef[40];

    type = 0;

    if (g_0x007f94ac == 0) {
        g_0x007f94ac = this;
        next = 0;
        prev = 0;
    } else {
        g_0x007f94ac->prev = this;
        next = g_0x007f94ac;
        prev = 0;
        g_0x007f94ac = this;
    }

    do {
    if (src == 0) {
        strcpy(nameA, nm1);  // 0x005c63c0
        strcpy(nameB, nm2);  // 0x005c63c0
        m40 = player->Y;
        m44 = player->X;
        m48 = player->ActorInfo->FloorZ + 0.25f;   // 0x005e620c
        m4c = player->Heading;
        m50 = player->ViewActorPitch;
        scale = 1.0f;
        sprintf(actorDef, "%s_ACTORDEF", nameB);  // 0x005c5f6c; 0x00609364
        result = ((g_pDisplay)->*(int (CDisplay::*)(char*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)(actorDef, m40, m44, m48, m4c, m50, 0.0f, 0, 0);   // 0x004b0120 (the caller's float arguments kept)
        actor = result;
        if (result == 0) break;
    } else {
        strcpy(nameA, src->nameA);  // 0x005c63c0
        strcpy(nameB, src->nameB);  // 0x005c63c0
        m40 = src->m40;
        m44 = src->m44;
        m48 = src->m48;
        m4c = src->m4c;
        m50 = src->m50;
        scale = src->scale;
        if (scale < 0.1f) scale = 1.0f;
        if (scale > 10.0f) scale = 1.0f;
        sprintf(actorDef, "%s_ACTORDEF", nameB);  // 0x005c5f6c; 0x00609364
        result = ((g_pDisplay)->*(int (CDisplay::*)(char*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)(actorDef, m40, m44, m48, m4c, m50, 0.0f, 1, 0);   // 0x004b0120 (the caller's float arguments kept)
        actor = result;
    }

    type = 7;
    if (actor == 0) {
        strcpy(nm1, g_0x0062ffe0);  // 0x005c63c0; 0x0062ffe0
    } else {
        result = _strnicmp(nameB, "LADDER", 6);  // 0x005d6660; 0x0060231c
        if (result == 0) {
            type = 6;
        }
        result = strncmp(nameA, string_GRASS, 6);  // 0x005c87b0; 0x0060fcf0
        if (result == 0) {
            type = 8;
        }
        t3dSetActorUserData(actor, type);   // 0x007f9ad4
        g_pDisplay->SetActorScaleFactor(actor, scale, 1); // 0x004aa6ac
    }
    } while (0);

}

