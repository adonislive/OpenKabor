
// 0x004a00d9 CDisplay_GetDagPointerByITS
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004a00d9
int CDisplay::GetDagPointerByITS(EQPlayer* entity, int equipSlot, int attachPt)
{
    EQPMInfo* actor;
    switch (equipSlot) {
        case 2:
            if (attachPt == 0) {
                actor = entity->ActorInfo;
                return (int)actor->DagShoulderRightPoint;
            }
            if (attachPt == 1) {
                actor = entity->ActorInfo;
                return (int)actor->DagShoulderLeftPoint;
            }
            break;
        case 0:
            if (attachPt == 0) {
                actor = entity->ActorInfo;
                return (int)actor->DagHead;
            }
            break;
        case 1:
            if (attachPt == 0) {
                actor = entity->ActorInfo;
                return (int)actor->DagChestPoint;
            }
            if (attachPt == 1) {
                actor = entity->ActorInfo;
                return (int)actor->DagTunicPoint;
            }
            break;
        case 3:
            if (attachPt == 0) {
                actor = entity->ActorInfo;
                return (int)actor->DagGauntletRightPoint;
            }
            if (attachPt == 1) {
                actor = entity->ActorInfo;
                return (int)actor->DagGauntletLeftPoint;
            }
            break;
        case 7:
            if (attachPt == 0) {
                actor = entity->ActorInfo;
                return (int)actor->DagRightPoint;
            }
            break;
        case 8:
            if (attachPt == 0) {
                actor = entity->ActorInfo;
                return (int)actor->DagLeftPoint;
            }
            break;
        case 5:
            actor = entity->ActorInfo;
            return (int)actor->DagPelvisPoint;
        case 6:
            actor = entity->ActorInfo;
            if (attachPt == 0)
                return (int)actor->DagLegLeftPoint;
            return (int)actor->DagLegRightPoint;
    }
    return 0;
}
