#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // strcpy, strcat (the real C runtime header)
#include "EQGfx_Dx8.h"   // t3dParticleSystemReplaceEmitterBinding
// 0x005074fa EQPlayer_do_change_form




#include "StringTable.h"

#include "CEverQuest.h"

#include "Packets.h"   // chngForm, message 0x4091

#pragma optimize("y", off)

#include "CDisplay.h"
#include "EQ_Character.h"
#include "EQMisc.h"   // strncpy_terminated 0x004ef43b
#include "EQPMInfo.h"
void EQPlayer::do_change_form(chngForm *cf)   // 0x005074fa
{
    int zero = 0;
    short savedRace = Race;
    EQPlayer* mountEntity = 0;
    short savedTexture;
    *(short *)&savedTexture = (signed char)Texture;
    int savedArmorType = GetArmorType(zero); // 0x00520020
    int savedActorInstance = 0;
    short savedFace;
    *(short *)&savedFace = Face;
    unsigned char savedGender = Gender;

    if ((int)ActorInfo == zero)
        return;
    if (*(int *)(int)ActorInfo == zero)
        return;

    

    {
        unsigned char genderByte = cf->gender;
        int genderInt = genderByte;
        if (genderInt != -1) {
            Gender = genderByte;
        }
    }

    if (cf->race != (short)0xffff) {
        Race = cf->race;
    }

    Texture = cf->texture;

    if ((signed char)cf->helmtexture != -1) {
        SetArmorType(zero, (signed char)cf->helmtexture); // 0x0052003c
    }

    if (cf->face != -1) {
        Face = (unsigned char)cf->face;
    }

    char nearBuf[128];
    char actorTag[32];
    int horseOk = 1;

    if (cf->race != 0x8f && cf->race != 0x8e) {
        GetActorTag(actorTag); // 0x0050845d
        strcat(actorTag, (const char *)"_ACTORDEF");  // 0x005c63d0; 0x005fc574

        if (cf->haircolor != 0xff || cf->beardcolor != 0xff ||
            cf->beard != 0xff || cf->hairstyle != 0xff) {
            HairStyle = cf->hairstyle;
            HairColor = cf->haircolor;
            BeardStyle = cf->beard;
            BeardColor = cf->beardcolor;
        } else {
            SetDefaultFacialFeaturesByFace(-1, 1, zero); // 0x005204ee
            g_pDisplay->UpdateAppearance((EQPlayer*)((int)this)); // 0x004a0233
        }
    } else {
        int type = (cf->race == 0x8f) + 7;
        char result = g_pDisplay->GetNearestActorTag(nearBuf, (void*)(type), (EQPlayer*)((int)this)); // 0x004aa727
        if (result != 1)
            horseOk = 0;
        else
            strncpy_terminated(actorTag, nearBuf, 0x1d);   // 0x004ef43b
    }

    if (horseOk) {
        EQPMInfo* actorPtr = ActorInfo;
        EQPlayer* mountVal = actorPtr->Mount;
        if (mountVal != (EQPlayer*)zero) {
            mountEntity = mountVal;
            Dismount(); // 0x0051ff5f
        }

        actorPtr = ActorInfo;
        int actInst = (int)(actorPtr)->ActorInstance;
        if (actInst != zero) {
            savedActorInstance = actInst;
            actorPtr->ActorInstance = (void*)zero;
        }

        strcpy(ActorInfo->ActorDef, actorTag);  // 0x005c63c0

        ActorInfo->IdleAnimation = 0x20;
        ActorInfo->Animation = 0xfe;
        ActorInfo->AnimationFlags = (unsigned char)zero;
        ActorInfo->Prototype = (void*)(zero);
        ActorInfo->ModelInfo = (void*)(zero);
        ActorInfo->DagHeadPoint = (void*)(zero);
        ActorInfo->DagHead = (void*)(zero);
        ActorInfo->Unknown290 = (void*)(zero);
        ActorInfo->DagRightPoint = (void*)(zero);
        ActorInfo->DagLeftPoint = (void*)(zero);
        ActorInfo->DagBlood = (void*)(zero);
        ActorInfo->DagBeardPoint = (void*)(zero);
        ActorInfo->DagGauntletLeftPoint = (void*)(zero);
        ActorInfo->DagGauntletRightPoint = (void*)(zero);
        ActorInfo->DagChestPoint = (void*)(zero);
        ActorInfo->DagHairPoint = (void*)(zero);
        ActorInfo->DagLegLeftPoint = (void*)(zero);
        ActorInfo->DagLegRightPoint = (void*)(zero);
        ActorInfo->DagPelvisPoint = (void*)(zero);
        ActorInfo->DagShieldPoint = (void*)(zero);
        ActorInfo->DagShoulderLeftPoint = (void*)(zero);
        ActorInfo->DagShoulderRightPoint = (void*)(zero);
        ActorInfo->DagTunicPoint = (void*)(zero);
        ActorInfo->DagChest1 = (void*)(zero);
        ActorInfo->DagChest2 = (void*)(zero);

        {
            int sizeVal = cf->size;
            cf = (chngForm *)sizeVal;
            if (sizeVal != zero) {
                if (sizeVal == -1) {
                    Height = -1.0f;
                } else {
                    Height = (float)(int)cf;
                }
            }
        }

        SetHeights(); // 0x0051f79b
        SetSounds(); // 0x0050c2c9

        ActorInfo->FloorZ = g_pDisplay->GetFloorHeight(Y, X, Z); // 0x004b395c

        {
            EQPMInfo* ap = ActorInfo;
            if (ap->FloorZ == (-1.0e+27f)) {   // 0x005e76f4
                ap->FloorZ = 1.0f;
            }
        }

        ActorInfo->DeathTimer = zero;
        g_pDisplay->CreatePlayerActor((EQPlayer*)((int)this)); // 0x004adf2c
        DisplayWeaponsAndArmor(); // 0x005079b0
        g_pDisplay->UpdatePlayerActor(this); // 0x004af76e
        ActorInfo->DeathTimer = zero;

        if ((int)this == (int)g_pSelf) {
            g_pDisplay->SetViewActorByName(g_pSelf->Name); // 0x004b3527
            if (g_pCharInfo != (EQ_PC*)zero) {
                g_pCharInfo->HandleSpecialPCAffects(zero); // 0x004c62bd
            }
        }

        if (mountEntity != (EQPlayer*)zero) {
            mountEntity->MakeRiderMountUp(); // 0x0051fcf5
        }

        ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(g_pSelf, 0x47, zero, zero, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's int last argument kept)

        if (g_pDisplay->is_ParticleSystemON()) { // 0x004a3caf
            t3dParticleSystemReplaceEmitterBinding(savedActorInstance, *(int *)(int)ActorInfo);   // 0x007f9c34
        }

        if (savedActorInstance != zero) {
            g_pDisplay->DeleteActor(savedActorInstance); // 0x004b0507
        }
    } else {
        Race = savedRace;
        Texture = (unsigned char)savedTexture;
        SetArmorType(zero, (short)savedArmorType); // 0x0052003c
        Face = (unsigned char)savedFace;
        Gender = savedGender;

        if ((int)this == (int)g_pSelf) {
            short outIdx;
            int affect = (int)(g_pCharInfo->GetPCSpellAffect(0x3a, &outIdx)); // 0x004c69fe
            g_pCharInfo->RemovePCAffect(affect); // 0x004cb0d4
            if (outIdx != -1) {
                g_pCharInfo->NotifyPCAffectChange((int)outIdx, 1); // 0x004c09b6
            }
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_UNABLE_TO_CHANGE_FORM, (bool*)(zero)), 0x108, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        }
    }
}

#pragma optimize("y", on)
