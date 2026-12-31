#include <string.h>  // strcpy, strlen (the real C runtime header)
// 0x004f274b UnPackNetPlayer (Mac: UnPackNetPlayer(EQPlayer*, EQNetPlayer*, int)): copies a spawn's EQNetPlayer into it
// From t4 (25 diffs): only invert if/else, keep everything else identical


#include "EQPlayer.h"

#include "EQMisc.h"   // EQNetPlayer, netphysicsinfo, physicsinfo
void __cdecl unpack_physics(physicsinfo* pi, netphysicsinfo* np, EQPlayer* entityPtr);   // unpack_physics 0x004f2405 (Mac's types)

int __cdecl UnPackNetPlayer(EQPlayer* targetEntity, EQNetPlayer* net, int)   // 0x004f274b
   // 1 unused trailing parameter(s): every caller passes 3 (cdecl, caller cleans up) -
{
    int resultCode = 1;
    if (!targetEntity || !net) {
        return 0;
    }

    char* entityBase = (char*)targetEntity;
#define E ((EQPlayer*)entityBase)   // the spawn, through the local entityBase (the bytes need it as the base)

    E->Height  = net->height;
    E->Face              = net->face;
    E->WalkSpeed = net->walk_speed;
    E->RunSpeed = net->run_speed;

    for (int slot = 0; slot < 9; slot++) {
        targetEntity->SetArmorTint(slot, net->tint[slot]); // 0x00520059
        targetEntity->SetArmorType(slot, net->armor_type[slot]); // 0x0052003c
    }

    E->SpawnId  = net->id;
    E->BodyType            = (int)net->bodytype;
    E->PetOwnerSpawnId  = net->leader_id;
    E->HpCurrent             = (int)net->hp_percentage;
    E->HpMax             = 100;
    E->HairColor = net->HairColor;
    E->BeardColor = net->BeardColor;
    E->EyeColor1 = net->LeftEye;
    E->EyeColor2 = net->RightEye;
    E->HairStyle = net->Hair;
    E->BeardStyle = net->Beard;
    E->AnimVariation = net->anim_variation;
    E->Deity = (unsigned short)net->deity;
    E->GuildId  = (unsigned short)net->guild;
    E->GuildStatus = (unsigned short)net->guild_status;
    E->Race  = net->crace;
    E->Type = net->NPC;
    E->Class = net->cclass;
    E->Gender = net->csex;
    E->Level = net->clevel;
    E->VisibilityState = net->is_invis;
    E->IsSneaking = net->is_sneaking;
    E->IsPlayerKill = net->pkill;
    E->StandingState = net->position;
    E->LightType = net->light;
    E->AnonymousState = (int)net->anonymous;
    E->IsAwayFromKeyboard = (int)net->afk;
    E->Unknown120 = (int)net->pc_summoned;
    E->IsLinkDead = net->linkdead;
    E->IsGameMaster = net->gm;
    E->LevitationState = (short)net->nograv;
    E->Texture = net->texture_type;
    E->HeadTexture = net->head_type;

    char* namePtr = net->name;
    // INVERTED: short-name path is THEN (fall-through)
    if (strlen(namePtr) < 0x40) {  // 0x005c69d0
        strcpy(E->Name, namePtr);  // 0x005c63c0
    } else {
        strcpy(E->Name, "NameTooLong");  // 0x005c63c0; 0x0060c6f4
    }
    strcpy(E->LastName, net->lastName);  // 0x005c63c0

    unsigned int aaRankVal = (unsigned int)net->title_nbr;

    E->Y  = 0.0f;
    E->AlternateAdvancementRank   = (int)aaRankVal;
    E->X  = 0.0f;
    E->Z  = 0.0f;
    E->Heading  = 0.0f;
    E->ViewActorPitch  = 0.0f;
    E->MovementSpeed  = 0.0f;
    E->MovementSpeedY  = 0.0f;
    E->MovementSpeedX  = 0.0f;
    E->MovementSpeedZ  = 0.0f;
    E->MovementSpeedHeading  = 0.0f;
    E->MovementSpeedPitch  = 0.0f;
    E->Pitch  = 0.0f;

    E->Unknown15C = (char)(net->temporaryPet == 1);

    netphysicsinfo* physicsData = &net->netphysics;
    g_InUnPackNetPlayer = 1;
    if (physicsData->accel == 'B' && net->netphysics.rate_h == 'B' &&
        net->netphysics.velocities == 0x12345678) {
        physicsData->accel             = 0;
        net->netphysics.rate_h         = 0;
        net->netphysics.velocities     = 0;
        resultCode = 2;
    }
    unpack_physics((physicsinfo*)&E->Y, physicsData, targetEntity);   // 0x004f2405
    g_InUnPackNetPlayer = 0;

    return resultCode;
}
