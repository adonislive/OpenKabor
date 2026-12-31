#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x004dbcf5 ProcessUpdateStats __cdecl -- trailing calls duplicated into BOTH branches

#include "CDisplay.h"
#include "EQPMInfo.h"



#include "CEverQuest.h"

class CEverQuest;
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (address taken)

extern "C" int  __cdecl send_message(int, int, int, int, int);          // 0x0054e51a; send_message
void __cdecl vehicle_premove(EQPlayer* vehicle);   // definer's C++ declaration; 0x0054d664
#include "EQMisc.h"   // physicsinfo, netphysicsinfo
#include "Packets.h"   // positionUpdate, message 0x40F3 (needs EQMisc.h first)
void __cdecl unpack_physics(physicsinfo* pi, netphysicsinfo* np, EQPlayer* entityPtr);   // unpack_physics 0x004f2405 (Mac's types)
void __cdecl vehicle_postmove(EQPlayer* mount);   // definer's C++ declaration; 0x0054d7a9

int __cdecl ProcessUpdateStats(unsigned short* movementPacket)   // 0x004dbcf5
{
    if (g_pEverQuest->GameState != 5)
        return 1;

    EQPlayer* entity;
    unsigned short entityId = ((positionUpdate*)movementPacket)->spawn_id;
    if (entityId > 0 && entityId < 0x1388)
        entity = g_EntityArray[entityId];
    else
        entity = 0;

    if (entity == 0) {
        EQPlayer* self = g_pSelf;
        if (self != 0) {
            EQPMInfo* p = (EQPMInfo*)self->ActorInfo;
            if (p != 0) {
                int t = g_pDisplay->GameTimeMs;
                if ((unsigned int)(t - (int)p->LastUpdateStatsTime) >= 0x3a98) {
                    p->LastUpdateStatsTime = t;
                    send_message((int)&g_world, OP_ZoneEntryResend, (int)movementPacket, 2, 1);   // 0x0054e51a
                }
            }
        }
        return 0;
    }

    // movementPacket is the position message (0x40F3): Packets.h's positionUpdate (the spawn id, then a netphysicsinfo)
    netphysicsinfo* physicsData;
    EQPMInfo* actor = (EQPMInfo*)entity->ActorInfo;
    if (actor != 0) {
        if (actor->Mount != 0) {
            int ts = g_pDisplay->GameTimeMs;
            actor->LastRenderTime = ts;
            entity = entity->ActorInfo->Mount;
        } else if ((int)actor->Rider != 0) {
            return 1;
        }
    }

    if ((physicsData = &((positionUpdate*)movementPacket)->physics)->accel == 0x42
        && (&((positionUpdate*)movementPacket)->physics)->rate_h == 0x42
        && (&((positionUpdate*)movementPacket)->physics)->velocities == 0x12345678) {
        entity->ActorInfo->MovementRepeatCount = 1;
        vehicle_premove(entity);   // 0x0054d664
        physicsData->accel = 0;
        (&((positionUpdate*)movementPacket)->physics)->rate_h = 0;
        (&((positionUpdate*)movementPacket)->physics)->velocities = 0;
        unpack_physics((physicsinfo*)&entity->Y, physicsData, entity);   // 0x004f2405
        vehicle_postmove(entity);   // 0x0054d7a9
        CDisplay* disp = g_pDisplay;
        if ((unsigned int)(disp->GameTimeMs - (int)entity->ActorInfo->LastRenderTime) > 0x2ee0) {
            disp->DoFloorCheck(entity, entity->Y, entity->X, entity->Z); // 0x005046cf
        }
        entity->ActorInfo->LastRenderTime = g_pDisplay->GameTimeMs;
        g_pDisplay->UpdatePlayerActor(entity); // 0x004af76e
        return 1;
    } else {
        entity->ActorInfo->MovementRepeatCount = 0;
        vehicle_premove(entity);   // 0x0054d664
        unpack_physics((physicsinfo*)&entity->Y, physicsData, entity);   // 0x004f2405
        vehicle_postmove(entity);   // 0x0054d7a9
        CDisplay* disp = g_pDisplay;
        if ((unsigned int)(disp->GameTimeMs - (int)entity->ActorInfo->LastRenderTime) > 0x2ee0) {
            disp->DoFloorCheck(entity, entity->Y, entity->X, entity->Z); // 0x005046cf
        }
        entity->ActorInfo->LastRenderTime = g_pDisplay->GameTimeMs;
        g_pDisplay->UpdatePlayerActor(entity); // 0x004af76e
        return 1;
    }
}
