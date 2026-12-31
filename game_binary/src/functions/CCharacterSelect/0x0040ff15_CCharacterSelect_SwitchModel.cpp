#include "CCharacterSelect.h"
#include "EQ_Character.h"   // the constants this file now names
// 0x0040ff15 CCharacterSelect_SwitchModel
// __stdcall, RET 0x14 = 5 stack args
// Args: EQPlayer* player, BYTE Gender, short Race, BYTE Face, BYTE Class
// __EH_prolog + new EQPMInfo SEH protection

#include <string.h>  // strcat (the real C runtime header)
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"









// 0x0040ff15 CCharacterSelect_SwitchModel
void __stdcall CCharacterSelect::SwitchModel(EQPlayer* player, unsigned char gender, short race, unsigned char face, unsigned char klass)
{
    char actorTag[32];

    player->Gender = gender;
    player->Race = (short)(race + 1);
    player->Class = klass;

    player->GetActorTag(actorTag); // 0x0050845d
    strcat(actorTag, "_ACTORDEF");  // 0x005c63d0; 0x005fc574

    player->Face = face;

    EQPMInfo* oldActor = (EQPMInfo*)player->ActorInfo;
    if (oldActor) {
        oldActor->~EQPMInfo();   // 0x00520efb
        ::operator delete(oldActor);  // 0x005c63b3
    }

    player->ActorInfo = new EQPMInfo(actorTag);
    player->Height = -1.0f;
    player->SetHeights(); // 0x0051f79b
    player->SetSounds(); // 0x0050c2c9

    player->ActorInfo->DeathTimer = 0;

    unsigned short* mt = &player->EquipmentMaterialType[0];
    unsigned int* mc = &player->EquipmentMaterialColor[0];
    int n = 9;
    do {
        *mt = 0;
        *mc = 0;
        mt++;
        mc++;
        n--;
    } while (n != 0);

    g_pDisplay->CreatePlayerActor(player);
    player->ActorInfo->DeathTimer = 0;
    g_pDisplay->SwapFace(player, player->Face, 0);

    if (player == g_pSelf) {
        short r = player->Race;
        if (r == RACE_TROLL || r == RACE_OGRE || r == RACE_DARK_ELF) {
            player->X = -315.0f;
            player->Z = 6.0f;
            player->Y = 0.0f;
        } else {
            player->Z = 7.0f;
            player->Y = 0.0f;
            player->X = 0.0f;
        }
        player->PositionOnFloor(); // 0x0050c1a9
        g_pDisplay->UpdatePlayerActor(player);
        g_pDisplay->SetViewActor((int)player->ActorInfo->ActorInstance);
        g_pDisplay->SetCCreateCamera(0);
    }
}
