
// 0x005046cf CDisplay::DoFloorCheck
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"


// 0x005046cf
void CDisplay::DoFloorCheck(EQPlayer* entity, float, float, float)
{
    if (WorldDisplayStarted == 0)
        return;
    EQPMInfo* actor = entity->ActorInfo;
    if (actor == 0)
        return;
    if ((int)(actor)->ActorInstance == 0)
        return;
    actor->AttachedEntity = 0;
    float h = ((g_pDisplay)->*(float (CDisplay::*)(int, float, float, float, int))&CDisplay::GetPlayerFloorHeight)((int)entity, entity->Y, entity->X, entity->Z, 1);   // 0x004b3a84 (definer declared int, int, float, float, char)
    if (h != (-1.0e+27f)) {   // 0x005e76f4
        entity->ActorInfo->FloorZ = h;
        return;
    }
    h = ((g_pDisplay)->*(float (CDisplay::*)(int, float, float, float, int))&CDisplay::GetPlayerFloorHeight)((int)entity, entity->Y, entity->X, entity->Z, 1);   // 0x004b3a84; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    if (h != (-1.0e+27f)) {   // 0x005e76f4
        entity->ActorInfo->FloorZ = h;
    }
}
