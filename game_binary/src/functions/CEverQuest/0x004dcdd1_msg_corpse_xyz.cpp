#include "EQPlayer.h"
#include "Packets.h"   // msgCorpseXYZ, message 0x4021

// 0x004dcdd1 msg_corpse_xyz
// PPC names it, msg_corpse_xyz(char*); ours was msg_corpse_position (file CEverQuest_HandleWorldMessage_FloorRelated_).
// Message 0x4021 (CorpsePosition), record msgCorpseXYZ.

#include "CDisplay.h"
#include "EQPMInfo.h"
// 0x004dcdd1
void __cdecl msg_corpse_xyz(msgCorpseXYZ* msg)   // 0x004dcdd1; message 0x4021
{
    unsigned short entityId = msg->id;
    EQPlayer* entity;
    if (entityId <= 0 || entityId >= 5000) {
        entity = 0;
    } else {
        entity = g_EntityArray[entityId];
    }
    if (entity) {
        entity->Y = msg->x;   // the wire x is EQPlayer::Y (Mac's names)
        entity->X = msg->y;
        entity->Z = msg->z;
        entity->MovementSpeed = 0.0f;
        entity->MovementSpeedY = 0.0f;
        entity->MovementSpeedX = 0.0f;
        entity->MovementSpeedZ = 0.0f;
        entity->MovementSpeedHeading = 0.0f;
        float zArg = entity->Z;
        zArg += 1.0f;   // 0x005e780c
        float height = ((g_pDisplay)->*(float (CDisplay::*)(EQPlayer*, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(   // 0x004b3a84 (definer: int, int, float, float, char)
            entity, entity->Y, entity->X, zArg, 0);
        if (height != (-1.0e+27f)) {   // 0x005e76f4
            entity->ActorInfo->FloorZ = height;
        }
        g_pDisplay->UpdatePlayerActor(entity); // 0x004af76e
    }
}
