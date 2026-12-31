#include "EQ_CharCreateS.h"
#include "EQ_Character.h"   // the constants this file now names
class EQPlayer;
// 0x00448875 EQ_CharSelS_SwitchModel

#include <string.h>  // strcat (the real C runtime header)
#include "CDisplay.h"
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (cdecl) -- own pick-any copy

#include "EQPlayer.h"
#include "EQPMInfo.h"





#include "EQ_CharSelS.h"
void EQ_CharSelS::SwitchModel(unsigned char gender, short race, unsigned char face, unsigned char klass)   // 0x00448875
{
    char actorTag[32];

    g_pSelf->Gender = gender;
    g_pSelf->Race = (short)(race + 1);
    g_pSelf->Class = klass;
    g_pSelf->GetActorTag(actorTag); // 0x0050845d
    strcat(actorTag, "_ACTORDEF");  // 0x005c63d0; 0x005fc574
    g_pSelf->Face = face;

    { EQPMInfo* a = (EQPMInfo*)g_pSelf->ActorInfo; if (a) { a->~EQPMInfo(); ::operator delete(a); } }   // 0x00520efb + operator delete (was: delete Actor -- ~EQPMInfo_s under its definer's current name)
    g_pSelf->ActorInfo = 0;
    g_pSelf->ActorInfo = new EQPMInfo(actorTag);

    g_pSelf->Height = -1.0f;
    g_pSelf->SetHeights(); // 0x0051f79b
    g_pSelf->SetSounds(); // 0x0050c2c9
    g_pSelf->ActorInfo->FloorZ = g_pDisplay->GetFloorHeight(g_pSelf->Y, g_pSelf->X, g_pSelf->Z);
    if (g_pSelf->ActorInfo->FloorZ == -1e27f) {
        EQTRACE("NO FLOOR when creating EQPlayer %s!\n", g_pSelf->Name);   // 0x00402314; 0x005feb7c
        g_pSelf->ActorInfo->FloorZ = 1.0f;
    }
    g_pSelf->ActorInfo->DeathTimer = 0;

    int i;
    for (i = 0; i < 9; i++) {
        g_pSelf->EquipmentMaterialType[i] = 0;
        g_pSelf->EquipmentMaterialColor[i] = 0;
    }

    g_pDisplay->CreatePlayerActor(g_pSelf);
    g_pDisplay->UpdatePlayerActor(g_pSelf);
    g_pDisplay->SetViewActor((int)g_pSelf->ActorInfo->ActorInstance);
    g_pSelf->ActorInfo->DeathTimer = 0;
    g_pDisplay->SwapFace(g_pSelf, g_pSelf->Face, 0);

    unsigned short r = g_pSelf->Race;
    if (r == RACE_TROLL || r == RACE_OGRE || r == RACE_DARK_ELF) {
        g_pSelf->Y = 0.0f;
        g_pSelf->X = -315.0f;
        g_pSelf->Z = 6.0f;
    } else {
        g_pSelf->Y = 0.0f;
        g_pSelf->X = 0.0f;
        g_pSelf->Z = 7.0f;
    }

    if (g_pCharCreateS == 0) {
        g_pDisplay->SetCCreateCamera(0);
    } else {
        g_pDisplay->SetCCreateCamera(g_pCharCreateS->FeatureType);
        g_pCharCreateS->BeardType = g_pSelf->HasAttachedBeard(); // 0x00520436
    }
}
