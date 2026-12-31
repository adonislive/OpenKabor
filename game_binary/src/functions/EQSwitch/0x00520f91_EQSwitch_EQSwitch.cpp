#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x0079874c; // the next free switch id (raised past each id the ctor takes)
#include "EQSwitch.h"
#include "CDisplay.h"
// 0x00520f91 EQSwitch::EQSwitch (member function, ECX=this, RET 0x14; old file label EQSwitch_EQSwitch_DoorLoadingCode,
// stand-in EQSwitch_l's ctor). Three sources: a file record (record), the server's DoorTable (doorTemplate), or a spawn's place
// (spawnData, doorName; no caller uses that branch).

class EQPlayer;

extern "C" char  g_0x0062ffe0[];   // empty string
// g_0x005e3c94: read as 0.001f (data placement: the literal sits at 0x005e3c94)
extern "C" float g_0x005e577c;     // 0.01

#include "EQMisc.h"   // EqGetTime 0x004f35e0
#include "EQGfx_Dx8.h"   // t3dSetActorUserData

#include "EQPlayer.h"
#include "EQPMInfo.h"

// 0x00520f91
EQSwitch::EQSwitch(EQSwitch* record, EQPlayer* spawnData, DoorTable* doorTemplate, char* doorName, int isTemplate)   // spawnData: a spawn (read at EQPlayer's Y / X / Heading / ViewActorPitch / ActorInfo->FloorZ; every caller passes 0)
{
    char actorDefName[80];

    EQSwitch* head = g_pSwitchList;
    if (head == 0) {
        g_pSwitchList = this;
        this->Next = 0;
        this->Prev = 0;
    } else {
        head->Prev = this;
        this->Next = g_pSwitchList;
        this->Prev = 0;
        g_pSwitchList = this;
    }
    this->KeyItemId = -1;
    this->Actor = 0;
    this->Scale = 100;
    this->IsTemplate = isTemplate;

    if (doorTemplate) {
        unsigned char id = doorTemplate->SwitchId;
        this->SwitchId = id;
        if ((int)id >= g_0x0079874c)
            g_0x0079874c = id + 1;
        strcpy(this->Name, doorTemplate->Name);  // 0x005c63c0
        this->SwitchType = doorTemplate->SwitchType;
        this->State = doorTemplate->State;
        this->DefaultState = doorTemplate->DefaultState;
        this->DefaultY = doorTemplate->Y;
        this->DefaultX = doorTemplate->X;
        this->DefaultZ = doorTemplate->Z;
        this->DefaultHeading = doorTemplate->Heading;
        this->DefaultPitch = (float)doorTemplate->Pitch;
        this->Param = doorTemplate->Param;
        this->Y = this->DefaultY;
        this->X = this->DefaultX;
        this->Z = this->DefaultZ;
        this->Heading = this->DefaultHeading;
        this->Pitch = this->DefaultPitch;
        this->Scale = doorTemplate->Scale;
        if (this->SwitchType != 0x35)
            ResetSwitchState(this->State); // 0x00521590
        sprintf(actorDefName, "%s_ACTORDEF", this->Name);  // 0x005c5f6c; 0x00609364
        if (this->IsTemplate == 0) {
            if (this->SwitchType == 0x35)
                this->Actor = 0;
            else
                this->Actor = ((g_pDisplay)->*(int (CDisplay::*)(char*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)(actorDefName, this->Y, this->X, this->Z, this->Heading, this->Pitch, 0.0f, 1, 0);   // 0x004b0120 (re-typed: the caller's float / int arguments kept)
        }
        LoadSwitchSounds(-1); // 0x00522072
    } else if (record) {
        unsigned char id = record->SwitchId;
        this->SwitchId = id;
        if ((int)id >= g_0x0079874c)
            g_0x0079874c = id + 1;
        strcpy(this->Name, record->Name);  // 0x005c63c0
        this->SwitchType = record->SwitchType;
        this->State = record->State;
        this->Y = record->Y;
        this->X = record->X;
        this->Z = record->Z;
        this->Heading = record->Heading;
        this->Pitch = record->Pitch;
        this->DefaultY = record->DefaultY;
        this->DefaultX = record->DefaultX;
        this->DefaultZ = record->DefaultZ;
        this->DefaultHeading = record->DefaultHeading;
        this->DefaultPitch = record->DefaultPitch;
        this->DefaultState = record->DefaultState;
        this->Clickable = record->Clickable;
        this->HasCombo = record->HasCombo;
        this->LockDifficulty = record->LockDifficulty;
        {
            int n = 5;
            do {
                this->LinkedCombo[5 - n] = record->LinkedCombo[5 - n];
                this->Combo[5 - n] = record->Combo[5 - n];
                this->ComboTarget[5 - n] = record->ComboTarget[5 - n];
                this->LinkedIds[5 - n] = record->LinkedIds[5 - n];
            } while (--n != 0);
        }
        this->Unknown5C = record->Unknown5C;
        this->KeyItemId = record->KeyItemId;
        this->Scale = record->Scale;
        this->Param = record->Param;
        strcpy(this->Unknown69, record->Unknown69);  // 0x005c63c0
        sprintf(actorDefName, "%s_ACTORDEF", this->Name);  // 0x005c5f6c; 0x00609364
        if (this->IsTemplate == 0) {
            if (this->SwitchType == 0x35)
                this->Actor = 0;
            else
                this->Actor = ((g_pDisplay)->*(int (CDisplay::*)(char*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)(actorDefName, this->Y, this->X, this->Z, this->Heading, this->Pitch, 0.0f, 1, 0);   // 0x004b0120 (re-typed: the caller's float / int arguments kept)
        }
    } else {
        this->SwitchId = GetNextUnusedSwitchId(); // 0x0052151d
        strncpy_terminated(this->Name, doorName, 0xf);   // 0x004ef43b
        this->SwitchType = 0;
        this->State = 0;
        this->DefaultState = 0;
        this->Y = spawnData->Y;
        this->X = spawnData->X;
        float fv = spawnData->ActorInfo->FloorZ;
        this->Z = fv + (0.001f);
        int headingBits = *(int*)&spawnData->Heading;   // an int move on purpose (measured): as float headingBits the code differs
        *(int*)&this->Heading = headingBits;
        this->Pitch = spawnData->ViewActorPitch;
        this->DefaultY = this->Y;
        this->DefaultX = this->X;
        this->DefaultZ = this->Z;
        this->DefaultHeading = this->Heading;
        this->DefaultPitch = this->Pitch;
        this->Clickable = 1;
        this->HasCombo = 0;
        this->LockDifficulty = 0;
        InitializeSwitchColors(); // 0x005214f2
        this->KeyItemId = -1;
        this->Param = -1;
        this->Scale = 100;
        if (this->SwitchType == 0x38)   // on purpose: the original tests the type it has just set to 0
            this->Param = (short)0xfffe;
        strcpy(this->Unknown69, g_0x0062ffe0);  // 0x005c63c0
        sprintf(actorDefName, "%s_ACTORDEF", this->Name);  // 0x005c5f6c; 0x00609364
        if (this->IsTemplate == 0) {
            if (this->SwitchType == 0x35)
                this->Actor = 0;
            else
                this->Actor = ((g_pDisplay)->*(int (CDisplay::*)(char*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)(actorDefName, this->Y, this->X, this->Z, this->Heading, this->Pitch, 0.0f, 0, 0);   // 0x004b0120 (re-typed: the caller's float / int arguments kept)
            if (this->Actor == 0)
                return;
        }
    }

    this->SpinSpeed = 0.0f;
    if (this->Scale == 0xff || this->Scale < 1)
        this->Scale = 100;
    if (this->KeyItemId == 0)
        this->KeyItemId = -1;
    this->ObjectType = 5;
    if (this->IsTemplate == 0) {
        if (this->Actor != 0)
            t3dSetActorUserData(this->Actor, (int)this);   // 0x007f9ad4
        int actor = this->Actor;
        if (actor != 0) {
            char t = this->SwitchType;
            if (t == 0x36 || (t == 0x39 && this->DefaultPitch == 1.0f) || t == 0x32) {   // 0x005e780c
                _imp__t3dSetActorInvisible(actor, 1);  // 0x007f9ac0
            } else if (t != 0x35) {
                g_pDisplay->SetActorScaleFactor(actor, (float)(int)this->Scale * g_0x005e577c, 1); // 0x004aa6ac
            }
        }
        this->LastChangeTime = EqGetTime();
    }
    return;
}
